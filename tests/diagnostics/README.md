# PluginWebView diagnostic skins

Test skins for the plugin bridge. They are meant to live in the fork as regression and diagnostic material.
Nothing here is installed automatically.

## Skins

| Folder | Mode | Purpose |
| --- | --- | --- |
| `WebViewBridgeDiagnostic/` | page (`URL`) | 37 scenarios against `RainmeterAPI`, measures, meters, lookup failures and reload. |
| `WebViewScriptDiagnostic/` | script (`ScriptFile`) | 12 `Update()` result shapes for the script mode. |

![WebViewBridgeDiagnostic](WebViewBridgeDiagnostic/preview.png)

![WebViewScriptDiagnostic](WebViewScriptDiagnostic/preview.png)

Required measures and meters have fixed names (`DiagCalc`, `DiagToggle`, `DiagTime`, `DiagDisabled`, `DiagMeter`).
The IDL documents `GetNumber`/`GetString`; `GetValue` does not exist.

## Bridge skin (`WebViewBridgeDiagnostic`)

1. Copy the folder into `Skins\`, refresh Rainmeter and load `WebViewBridgeDiagnostic.ini`.
2. Optional but recommended: enable *Manage > Settings > Log to file* (and Debug mode) so the log survives a crash.
3. Each scenario fetches its own prerequisites, so it can run alone after a page reload. **Run all** executes every green and yellow scenario in order.
4. Colours: green = read-only, yellow = writes or edge cases (it restores what it changes), red = may close Rainmeter. Red scenarios stay disabled until *allow red* is checked and run one at a time.
5. Each scenario writes `BEFORE` and `AFTER` lines. With *mirror* on, they are also sent to `Rainmeter.log` through `api.Log`, so the last `BEFORE` without an `AFTER` names the failing stage after a crash.
6. For a crash, run ProcDump first, for example `procdump64.exe -e -ma Rainmeter.exe <folder>`, and keep the dump local: it contains process memory.

| Group | Covers |
| --- | --- |
| 1 | API object, unknown member (the dashboard's `__isFallback` pattern), `Log`, `GetVariable`, `GetOption`, `Bang` |
| 2 | Measure getters, case-insensitive lookup, string value of numeric vs time measures, 500-call loop, `Disabled` / `disabled` spelling (IDL vs README), mutation and restore |
| 3 | Lookups that fail: missing name, meter name for a measure, empty name, very long name |
| 4 | Meter properties in both spellings, mutation and restore, `Update()` |
| 5 | 100 live proxies, refresh with live proxies, repeated refresh, deactivate from the page, 20 refreshes in one bang (5.5), five deactivate/activate cycles that unload and reload the DLL (5.6) |

## Script skin (`WebViewScriptDiagnostic`)

1. Copy the folder into `Skins\` and load `WebViewScriptDiagnostic.ini`.
2. Click a scenario button. It rewrites `Scenario` in the installed ini (`!WriteKeyValue`) and refreshes the skin.
3. The skin shows the string and numeric value the plugin returns, and every update also writes one `script-result scenario=<name> string=<...> number=<...>` line to `Rainmeter.log` (enable *Log to file*). Paste those lines to compare with the table.

| Scenario | `Update()` returns | What to observe |
| --- | --- | --- |
| `ok` | `'tick N'` | baseline |
| `number` | `42` | numeric value 42 |
| `empty` / `emptyfile` | `''` / no script | empty result handling |
| `nullval` / `undef` | `null` / `undefined` | what string the plugin keeps |
| `object` | `{a:1,b:[2,3]}` | JSON text passes through |
| `escape` | newline, `ñ`, `"`, `\` | JSON escapes are not decoded |
| `throws` | throws | result string when the script fails |
| `nodef` | no `Update` defined | fallback branch |
| `syntax` | syntax error | plugin has no syntax error handling |
| `slow` | busy loop 1.5 s | overlapping asynchronous calls |

## Automated run (bridge skin)

`WebViewBridgeDiagnostic` also hosts four ScriptFile-mode plugin instances (`ScriptSeq`, `ScriptSyntax`, `ScriptNodef`, `ScriptEmptyFile`) in the same skin window. Nothing runs until you press a Start button:

- **Start: green+yellow** starts script polling and runs every green and yellow scenario in order.
- **Start: green+yellow+red** does the same and then runs the red lookups (3.1-3.6). Scenarios that reload or unload the skin (5.2-5.6) are never part of a Start run, because they destroy the page; run them by hand.

Everything is written to `Rainmeter.log` (mirror on):

- `[diag] BEFORE/AFTER ...` for every scenario, plus `--- start` and `--- finished` lines;
- `script-poll <name> tick=N string=<JSON> number=N`, read through the bridge once per second for 45 ticks (JSON keeps quotes and escapes visible);
- `script-ini <name> tick=N number=N`, written by the .ini itself with `OnUpdateAction` from skin load on.

`ScriptSeq` repeats one result shape per update: string, number, empty, `null`, `undefined`, object, escapes, numeric string, boolean, array, exception, 1.5 s busy loop, 5,000 characters, emoji, then a `cycle-end` marker. Because it loops, polling can start at any time; 45 ticks cover about three cycles. The plugin reads each result asynchronously, so a poll can see the value of the previous update.
The older `WebViewScriptDiagnostic` skin stays as the manual, one-scenario-per-click variant.

## Known expectations on the original v0.1.0 binary

- Distributed DLL, built against another Rainmeter layout: `GetMeasure` closes Rainmeter on Rainmeter 4.5.28.3936.
- Rebuilt from the same commit against 4.5.28.3936: `GetMeasure` and `GetNumber` work; `GetString` of a numeric measure is empty.
