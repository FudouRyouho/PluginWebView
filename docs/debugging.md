# Historical debugging reference

This retired fork receives no further maintenance or support; these procedures are retained for provenance, not an invitation to expect fixes.

The method that found the crashes fixed in 0.1.1. The loop is: reproduce, capture, read, change, run the same reproduction again. Build a debuggable DLL first ([building.md](building.md#a-build-you-can-debug)).

## 1. Rainmeter's own log

*Manage > Settings*: turn on **Log to file** and **Debug mode**. The file is `%APPDATA%\Rainmeter\Rainmeter.log`. Useful lines:

- `Rainmeter <version> (64-bit)`, `Build commit: ...`: the version you are testing. The plugin is only known to work with the Rainmeter version named in its release.
- `Plugin loaded: <path>` / `Plugin unloaded: <path>`: which DLL was loaded, and when it was unloaded.
- `Navigate to:` followed by the URL: one per WebView creation. An empty URL means a callback ran on an instance that no longer existed.
- `ERRO` / `WARN` lines from skins and plugins.

In the cases we saw, the file only held what was written since Rainmeter last started, so **copy it before restarting Rainmeter** after a crash. Debug mode is verbose and slows Rainmeter; turn it off afterwards.

## 2. Make every step leave a trace

Run the diagnostic skins in [tests/diagnostics](../tests/diagnostics/README.md). With *mirror* on, every scenario writes a `BEFORE` line to `Rainmeter.log` before it runs and an `AFTER` line when it ends, so after a crash the last `BEFORE` without an `AFTER` names the stage that died. Scenarios marked red may close Rainmeter: save your layout first.

## 3. Capture a crash

- **Event Viewer** (*Windows Logs > Application*, event 1000, *Application Error*): faulting module, exception code and offset. The exception inside a user callback is reported as `0xc000041d`; the original code (often `0xc0000005`) is in the event, not in the dump.
- **ProcDump** (Sysinternals), started *before* reproducing:

  ```powershell
  & "<path>\procdump64.exe" -e -ma Rainmeter.exe <folder>
  ```

  `-e` waits for an unhandled exception and `-ma` writes a full dump (about 200-250 MB). It writes one dump and exits. Do not use `-i`: it installs ProcDump as a permanent post-mortem debugger. In PowerShell the call operator `&` is required.

A full dump contains the process memory (paths, page contents, anything loaded). Keep dumps local and do not attach them to issues; paste the analysis output instead and read it before sharing.

## 4. Read the dump with WinDbg

Open the `.dmp` (*File > Open dump file*), then run each command on its own line (WinDbg rejects `.ecxr k` as one command):

```
.sympath+ <folder with the PDB of the DLL that crashed>
.reload /f WebView.dll
!analyze -v
.ecxr
kb
```

`.ecxr` switches to the exception context; `kb` is the stack. Other commands that paid off:

| Command | Use |
| --- | --- |
| `lm` / `lmu` | loaded modules / modules that were already unloaded, with their address ranges |
| `!address <addr>` | what a bad address is: free, reserved, which module overlapped it in the past |
| `u <module>+<offset> L20` | disassembly around a plugin offset from the stack |
| `du @rcx`, `dq <addr> L4` | a string or a few pointers held in a register or object |
| `r` | registers at the fault |

The PDB must belong to the exact DLL that crashed. If frames show `module+0x...` instead of names, the PDB did not load.

## 5. What the patterns meant here

| You see | It meant |
| --- | --- |
| A pointer that is not a pointer: its bytes read as ASCII or UTF-16 text (for example `0x0073006a002e0065` is `e.js`) | memory that was freed and reused: a use after free, or a structure read with the wrong layout |
| `purecall` / `pure virtual function called` | a call through the table of an object that was already destroyed |
| A faulting address inside the range `lmu` / `!address` give for an unloaded module | something still held a pointer into a DLL after Rainmeter unloaded it |
| An invalid pointer passed to a string comparison while looking a measure up | the plugin reading Rainmeter's internal classes with a layout other than the running build's |
| `0xc0000409` from `abort` | a fast fail; read the callers of `abort`, not `abort` itself |

## 6. Compare with the Rainmeter you run

The plugin reads Rainmeter's internal classes, so find out exactly which Rainmeter is running (first lines of `Rainmeter.log`) and read that version's source: clone Rainmeter and use a worktree at the matching tag (`git worktree add ..\rainmeter-<tag> <tag>`). The `Build commit` line identifies the revision.

## 7. Prove the fix

Run the scenario that crashed, repeatedly and with more than one plugin instance in the skin. Several of these failures were intermittent: a run that passes once is weak evidence. Look for the mechanism, not only for the absence of a crash. For the lifecycle fixes that was: no `Navigate to:` with an empty URL, `Plugin loaded` and `Plugin unloaded` balanced, and no new dump.

## What to put in a crash report

Rainmeter and plugin versions (including the `Build commit` line), the Windows build, the WebView2 runtime version, the scenario or skin that triggers it, the Event Viewer entry, the stack from `kb` (not the dump), and the relevant lines of `Rainmeter.log`.
