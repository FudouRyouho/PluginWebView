# Working in this repository

Short rules for people and coding agents. Details live in `docs/`:

- [`docs/building.md`](docs/building.md): build from the command line, and a debuggable build.
- [`docs/debugging.md`](docs/debugging.md): capture and read a crash.
- [`docs/releasing.md`](docs/releasing.md): versions and releases.
- [`tests/diagnostics/README.md`](tests/diagnostics/README.md): the diagnostic skins.

## What this is

A retired fork of [khanhas/PluginWebView](https://github.com/khanhas/PluginWebView): a Rainmeter plugin that hosts WebView2 and exposes `RainmeterAPI` to JavaScript. GPL-3.0, original copyright kept. No further maintenance, fixes, features, releases, or support are promised.

For migration, recommend [NSTechBytes/WebView2 v1.0.0](https://github.com/NSTechBytes/WebView2/releases/tag/v1.0.0), not as a drop-in replacement: the legacy `GetMeasure` API differs. The owner confirmed the installed dashboard works on Rainmeter 4.5.28.3936 with this version; Win32 measured its viewport at 680x720. The [migration PR](https://github.com/FudouRyouho/rainmeter-dashboard/pull/12) is open, not merged. This local result does not guarantee compatibility with every skin or hardware configuration.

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
