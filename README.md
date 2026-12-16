> **Retired fork.** No further maintenance, fixes, features, releases, or support are promised. This fork continues the original work of [khanhas/PluginWebView](https://github.com/khanhas/PluginWebView) by khanhas and retains its GPL-3.0 license and original copyright.
>
> For migration, we recommend [NSTechBytes/WebView2 v1.0.0](https://github.com/NSTechBytes/WebView2/releases/tag/v1.0.0) as an alternative. It is not a drop-in replacement: the legacy `GetMeasure` API differs. The owner confirmed the installed dashboard works with this version on Rainmeter 4.5.28.3936; its viewport was measured at 680x720 via Win32. The [dashboard migration PR](https://github.com/FudouRyouho/rainmeter-dashboard/pull/12) is open, not merged. This local verification does not guarantee compatibility with every skin or hardware configuration.

# PluginWebView
Plugin to take advantage of [Microsoft Edge WebView2](https://docs.microsoft.com/en-us/microsoft-edge/webview2/) to display web content on a skin.
- WebView window is attached into skin window so all skin configuration is respected (position, Z index, transparency,...)
- Small memory usage and extremely fast skin loading time
- Natively retrieve other Rainmeter measures' and plugins' values in JavasSript runtime
- Web renderer provides unlimited rendering capabilites. And there are massive widget resources from the internet (Codepen, CSSHint.com, ...) that you customsize and make them functional

In example skins package, I demostrated how to setup WebView plugin measure and skin window to contain WebView window correctly.

Skin "player" and "visualizer" show how `RainmeterAPI` object is used to get AudioLevel and WebNowPlaying plugins values.
Skin "visualizer", "Miku" and "Minecraft" show 3D render capability. Note that they are for fun only, 3D rendering usew too much CPU and RAM.
"visualiser" is also interactable with mouse (zoom, pan, move)

All of these widgets are downloaded from the internet, I will credit their authors properly later.

![pic1](./demo/pic1.png)

## Historical download instructions

These instructions describe existing releases, not a promise of further releases or support.
- Download `PluginWebView_<version>_rm<Rainmeter>_x64_x86.zip` from the [latest release](https://github.com/FudouRyouho/PluginWebView/releases/latest) of this fork and copy `x64/WebView.dll` (or `x86/WebView.dll` for 32-bit Rainmeter) to `%APPDATA%\Rainmeter\Plugins`. The file name carries the Rainmeter version the DLL was built against. The plugin reads Rainmeter's internal classes, so use the build that matches your Rainmeter, or build it yourself (see [Historical development and diagnostics](#historical-development-and-diagnostics)).
- Check the files against `SHA256SUMS.txt` from the same release. The DLLs are not code-signed.
- The Example Skins package in the original project's [v0.1.0 release](https://github.com/khanhas/PluginWebView/releases/tag/v0.1.0) installs the example skins together with the original plugin DLL, which crashes in the situations described in the [issues](https://github.com/FudouRyouho/PluginWebView/issues/2). Install it for the skins, then replace its `WebView.dll` with the one from this fork's release.
- In first plugin load, it will prompt you to download and install WebView2 runtime if your Windows hasn't had it already. Click OK will open download link directly.

## Historical API documentation

The following describes this retired plugin, not the migration target.
Methods and properties of JavaScript object that are binded directly to their native objects
### `RainmeterAPI`
| Type | Name | Param | Return | Description |
| :--- | :--- | :--- | :--- | :--- |
| Method |`GetMeasure` | `(sectionName: string)` | MeasureObject | Get a measure object from its name |
| Method |`GetMeter` | `(sectionName: string)` | MeterObject | Get a meter object from its name |
| Method |`GetVariable` | `(variableName: string)` | string | Get a variable value |
| Method |`GetOption` | `(optionName: string, replaceVariables: boolean)` | string | Get a option of current Plugin measure |
| Method |`GetOption` | `(optionName: string, replaceVariables: boolean)` | string | Get a option of current Plugin measure |
| Method |`Bang` | `(command: string)` | | Send bang/bangs to skin |
| Method |`Log` | `(message: string)` | | Log a Notice message |

### MeasureObject
MeasureObject returned from a `Rainmeter.GetMeasure` call has these following methods and properties:

| Type | Name | Param | Return | Description |
| :--- | :--- | :--- | :--- | :--- |
| Method |`GetString` | `()` | string | Get measure string value |
| Method |`GetNumber` | `()` | number | Get measure numberic value |
| Method |`GetOption` | `(optionName: string, replaceVariables: boolean)` | string | Get a option of measure |
| Method |`Command` | `(command: string)` | | Send a command to measure (similar to "!CommandMeasure" bang) |
| Method |`Update` | `()` | |
| Property (get, set) |`disabled` | | boolean  | Whether measure is [disabled](https://docs.rainmeter.net/manual/measures/general-options/#Disabled) |
| Property (get, set) |`paused` | | boolean | Whether measure is [paused](https://docs.rainmeter.net/manual/measures/general-options/#Paused) |
| Property (get, set) |`dynamicVariables` | | boolean | Whether measure should [re-read its options every update](https://docs.rainmeter.net/manual/variables/#DynamicVariables) |


### MeterObject
MeterObject returned from a `Rainmeter.GetMeter` call has these following methods and properties:

| Type | Name | Param | Return | Description |
| :--- | :--- | :--- | :--- | :--- |
| Method |`GetOption` | `(optionName: string, replaceVariables: boolean)` | string | Get a option of meter |
| Method |`Update` | `()` | |
| Property (get, set) |`hidden` | | boolean  | Whether meter is [hidden](https://docs.rainmeter.net/manual/meters/general-options/#Hidden) |
| Property (get, set) |`dynamicVariables` | | boolean | Whether meter should [re-read its options every update](https://docs.rainmeter.net/manual/variables/#DynamicVariables) |
| Property (get, set) |`x` | | int  | Meter X position |
| Property (get, set) |`y` | | int  | Meter Y position |
| Property (get, set) |`width` | | int | Meter width |
| Property (get, set) |`height` | | int | Meter height |

![demo2](./demo/pic2.png)


## Historical development and diagnostics

The following build and diagnostic procedures are retained for reference; they do not promise continued maintenance or support.
1. Clone the Rainmeter repo at the release this plugin is verified against, and this repo
```bash
git clone --branch v4.5.28.3936 https://github.com/rainmeter/rainmeter
git clone https://github.com/FudouRyouho/PluginWebView
```
2. Open Rainmeter solution in Visual Studio
3. Add PluginWebView project into Rainmeter solution
4. Build PluginWebView only, you don't need to build Rainmeter.
5. Copy WebView.dll to `%APPDATA%\Rainmeter\Plugins`

The plugin reads Rainmeter's internal classes (`Skin`, `Measure`), so build it against the Rainmeter version you run; this fork is verified with 4.5.28.3936. [`.github/workflows/build.yml`](.github/workflows/build.yml) historically built x64 and Win32 on pull requests and is the reference for a command-line build (checkout layout, NuGet restore, MSBuild properties).

### Tests
CI only proves the project compiles and links; a hosted runner cannot load a Rainmeter skin. Behaviour is checked inside Rainmeter with the diagnostic skins in [`tests/diagnostics`](tests/diagnostics/README.md): scenarios for the `RainmeterAPI` bridge, failed lookups, `ScriptFile` mode, and for refreshing and unloading a skin. Every step is written to `Rainmeter.log`, so the last stage before a crash stays on record.

To run them, copy the two skin folders into your Rainmeter `Skins` folder, turn on *Log to file* in Rainmeter's settings, load a skin and press a Start button. The [diagnostics README](tests/diagnostics/README.md) lists the scenarios, the ones that may close Rainmeter, and how to capture a crash dump.
