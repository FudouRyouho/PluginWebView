# Working in this repository

Short rules for people and coding agents. Details live in `docs/`.

## What this is

A retired fork of [khanhas/PluginWebView](https://github.com/khanhas/PluginWebView): a Rainmeter plugin that hosts WebView2 and exposes `RainmeterAPI` to JavaScript. GPL-3.0, original copyright kept. No further maintenance, fixes, features, releases, or support are promised.

For migration, recommend [NSTechBytes/WebView2 v1.0.0](https://github.com/NSTechBytes/WebView2/tree/v1.0.0), not as a drop-in replacement. The legacy `GetMeasure` API differs; migration and native dashboard testing remain pending.

## Historical build and test reference

- CI (`.github/workflows/build.yml`) builds x64 and Win32 against Rainmeter `RAINMETER_TAG`. It is the reference for building from the command line.
- CI only compiles. Behaviour is checked inside Rainmeter with `tests/diagnostics` (see its README).
- The plugin depends on Rainmeter's internal classes. Build against the Rainmeter version you run.

## Contribution guidance

- This fork is retired; do not expect issues or pull requests to receive maintenance or support.
- **This repository is a GitHub fork. Always pass `--repo FudouRyouho/PluginWebView` (and `--base main`) to `gh` commands; their default target is the original repository.** Nothing is proposed upstream unless the owner asks for it.
- For any authorized documentation changes, use English and keep each change reviewable.
- Keep each file's existing line endings and BOM.
- Never commit secrets, credentials or crash dumps; a dump contains process memory.

## Versions and releases

No releases are planned. `docs/releasing.md` retains the historical versioning and release procedures for reference.
