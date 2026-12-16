# Historical building reference

This retired fork receives no further maintenance or support; these instructions are retained for provenance, not a promise of future builds or releases.

How to build the plugin from the command line. [`.github/workflows/build.yml`](../.github/workflows/build.yml) does exactly this on every pull request; if the two disagree, the workflow is right.

## What you need

- Visual Studio (or its Build Tools) with the C++ desktop workload, a Windows SDK, MSBuild and the MSVC toolset. The project declares `v143`; `v145` also builds (see "Conformance mode" below).
- NuGet, to restore two native packages (versions fixed by `packages.config`): `Microsoft.Web.WebView2` 1.0.1054.31 and `Microsoft.Windows.ImplementationLibrary` 1.0.211019.2.
- The Rainmeter source at the release the plugin is verified against (`RAINMETER_TAG` in the workflow, currently `v4.5.28.3936`). The plugin includes Rainmeter's internal headers and links its import library. That tag ships the prebuilt `Plugins\API\x64\Rainmeter.lib` and `x32\Rainmeter.lib`; newer Rainmeter trees do not.
- To run the result: the WebView2 runtime and a Rainmeter of the same version.

## Folder layout

The project hard-codes where it looks for the NuGet packages (`..\..\Source\Repos\rainmeter\packages`, relative to the project folder), so the layout matters. The workflow uses:

```
<root>\build\PluginWebView                 this repository
<root>\rainmeter                           Rainmeter at RAINMETER_TAG
<root>\Source\Repos\rainmeter\packages     restored NuGet packages
```

## Commands

From `<root>` (PowerShell):

```powershell
git clone --branch v4.5.28.3936 https://github.com/rainmeter/rainmeter rainmeter
nuget restore build\PluginWebView\packages.config -PackagesDirectory Source\Repos\rainmeter\packages -Source https://api.nuget.org/v3/index.json

msbuild build\PluginWebView\PluginWebView.vcxproj `
  "-p:SolutionDir=$PWD\rainmeter\\" `
  -p:Configuration=Release -p:Platform=x64 `
  "-p:OutDir=$PWD\out\x64\\" "-p:IntDir=$PWD\out\x64\obj\\" `
  "-p:ForceImportBeforeCppTargets=$PWD\build\PluginWebView\ci\overrides.props" `
  -m -v:minimal
```

Use `-p:Platform=Win32` for the 32-bit DLL. Notes:

- `SolutionDir` is not set when you build the project alone, and it needs a trailing backslash (two in a quoted argument).
- **Always set `OutDir`.** The project's Release|x64 configuration writes straight into `%APPDATA%\Rainmeter\Plugins`.
- Add `-p:PlatformToolset=v145` (or whatever you have) if `v143` is not installed.

### Conformance mode

The project enables conformance mode, and Rainmeter 4.5.28.3936's headers are not clean under it on current toolsets (for example `Common\StringUtil.h` fails with C7510). [`ci/overrides.props`](../ci/overrides.props) turns it off for the build without touching the project; that is what `ForceImportBeforeCppTargets` loads.

## A build you can debug

The Release configuration is optimized and its stacks are hard to read. For debugging, build the same source unoptimized with a full PDB. Save this as a props file and load it with `ForceImportBeforeCppTargets` instead of `overrides.props`:

```xml
<Project xmlns="http://schemas.microsoft.com/developer/msbuild/2003">
  <ItemDefinitionGroup>
    <ClCompile>
      <ConformanceMode>false</ConformanceMode>
      <Optimization>Disabled</Optimization>
      <DebugInformationFormat>ProgramDatabase</DebugInformationFormat>
      <FunctionLevelLinking>false</FunctionLevelLinking>
      <IntrinsicFunctions>false</IntrinsicFunctions>
      <WholeProgramOptimization>false</WholeProgramOptimization>
    </ClCompile>
    <Link>
      <GenerateDebugInformation>true</GenerateDebugInformation>
      <OptimizeReferences>false</OptimizeReferences>
      <EnableCOMDATFolding>false</EnableCOMDATFolding>
      <LinkTimeCodeGeneration>Default</LinkTimeCodeGeneration>
    </Link>
  </ItemDefinitionGroup>
</Project>
```

Keep the DLL and its PDB together and never mix them with another build: a dump is only readable with the PDB of the exact DLL. This build still uses the normal (`/MD`) C runtime on purpose; a `/MDd` build would need the debug runtime DLLs to be loadable inside `Rainmeter.exe` (not tried). See [debugging.md](debugging.md) for what to do with it.

## Checking what you built

- Version resource: `(Get-Item out\x64\WebView.dll).VersionInfo` must show `FileVersion` equal to the version in `PluginWebView.rc` and `ProductVersion` ending in `(64-bit)` (or `(32-bit)` for Win32). CI checks this.
- Dependencies: `dumpbin -dependents WebView.dll` (from a Visual Studio developer prompt) should list only the release runtime (`MSVCP140`, `VCRUNTIME140`, `api-ms-win-crt-*`), `Rainmeter.dll` and system DLLs. Write the option as `-dependents`; Git Bash turns `/dependents` into a path.
- Which file Rainmeter really loaded: the `Plugin loaded:` line in `Rainmeter.log` (see [debugging.md](debugging.md)). Install the DLL in the folder that line names.
