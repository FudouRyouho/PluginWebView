# Working in this repository

Short rules for people and coding agents. Details live in `docs/`.

## What this is

A maintained fork of [khanhas/PluginWebView](https://github.com/khanhas/PluginWebView): a Rainmeter plugin that hosts WebView2 and exposes `RainmeterAPI` to JavaScript. GPL-3.0, original copyright kept.

## Build and test

- CI (`.github/workflows/build.yml`) builds x64 and Win32 against Rainmeter `RAINMETER_TAG`. It is the reference for building from the command line.
- CI only compiles. Behaviour is checked inside Rainmeter with `tests/diagnostics` (see its README).
- The plugin depends on Rainmeter's internal classes. Build against the Rainmeter version you run.

## How changes go in

- Work is issue driven: open an issue, branch from `main`, open a pull request that references it, wait for CI, merge. Small documentation changes may go straight to `main`.
- **This repository is a GitHub fork. Always pass `--repo FudouRyouho/PluginWebView` (and `--base main`) to `gh` commands; their default target is the original repository.** Nothing is proposed upstream unless the owner asks for it.
- Conventional Commits, in English: `fix:`, `test:`, `ci:`, `docs:`, `chore:`. Keep each commit to one reviewable unit, with its tests and docs.
- Keep each file's existing line endings and BOM.
- Never commit secrets, credentials or crash dumps; a dump contains process memory.

## Versions and releases

Follow `docs/releasing.md`: the version lives in `PluginWebView.rc`, release files are named with the Rainmeter version, and a release is tested with its own binaries before it is published.
