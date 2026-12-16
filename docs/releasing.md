# Historical release procedures

This fork is retired. No further maintenance, fixes, features, releases, or support are promised, and no releases are planned. The procedures below are retained as historical reference, not instructions to publish a new release.

## Version numbers

The plugin follows semantic versioning while it is below 1.0:

- `0.1.x`: fixes that do not change what a consumer observes (crashes, leaks, internal robustness).
- `0.x.0` (next minor): anything that changes observable behaviour or the bridge contract, for example the numeric value of `ScriptFile` mode lagging one update behind its string, undecoded JSON escapes, the text `null` standing for errors, or boolean properties returning `0`/`1`. Breaking changes also bump the minor while the major is 0.

The version lives in one place, `PluginWebView.rc`, in two fields that must change together:

- `FILEVERSION a,b,c,0`
- `#define STRPRODUCTVER "a.b.c"`

CI fails when the two disagree, when the built DLL's `FileVersion` is not `a.b.c`, or when its `ProductVersion` is not `WebView Plugin a.b.c (64-bit)` for x64 and `... (32-bit)` for Win32. The release tag is `v` plus the same version (`v0.1.1`).

## The Rainmeter version is part of the release

The plugin reads Rainmeter's internal classes, so a DLL is only known to work with the Rainmeter version it was built and tested against. That version is `RAINMETER_TAG` in `.github/workflows/build.yml`, and every release states it in its name, its notes and `BUILD-INFO.txt`.

## Release files

For version `X.Y.Z` built against Rainmeter `R`:

| File | Content |
| --- | --- |
| `PluginWebView_X.Y.Z_rmR_x64_x86.zip` | `x64/WebView.dll`, `x86/WebView.dll` (same layout as the original project's DLL zip) and `BUILD-INFO.txt` |
| `PluginWebView_X.Y.Z_rmR_symbols.zip` | the matching PDB files |
| `SHA256SUMS.txt` | SHA-256 of the DLLs and of both zips |

`BUILD-INFO.txt` records the plugin version, the Rainmeter tag, the commit, the toolset and the CI run that built the files.

## Making a release

1. Open an issue and a pull request `chore: release X.Y.Z` that bumps the two version fields. CI must pass, including the version check. Merge it.
2. Tag the merged commit `vX.Y.Z` and push the tag. The `release` workflow (`.github/workflows/release.yml`) builds x64 and Win32 through the `build` workflow, fails if the tag is not `v` plus the plugin version, packs the files above and creates a **draft** release from the tagged commit. Pull requests that change the workflow and manual runs are dry runs: they pack the files and upload them as a workflow artifact, without creating a release.
3. Test the draft's own binaries, not a local build, with the checklist below.
4. Publish the release, then update the README download section with the exact version and file names.

## Test checklist

Inside Rainmeter, using the Rainmeter version named in the release:

1. Check the DLL against `SHA256SUMS.txt` and copy `x64/WebView.dll` to `%APPDATA%\Rainmeter\Plugins`.
2. Turn on *Log to file*; keep ProcDump ready (`procdump64.exe -e -ma Rainmeter.exe <folder>`).
3. Load `tests/diagnostics/WebViewBridgeDiagnostic` and press **Start: green+yellow+red**.
4. Run the reload and unload scenarios by hand: 5.2, 5.3, 5.4, 5.5, 5.6.
5. Pass: Rainmeter stays alive, no dump is written, `Rainmeter.log` has no unexpected `ERRO` line, and no `Navigate to:` call has an empty URL.

The Win32 DLL is only checked by CI unless a 32-bit Rainmeter is available.

## Release notes

State the Rainmeter version, what changed, what is not fixed, which binary was tested, where the files were built (commit and CI run), and that the DLLs are not code-signed.
