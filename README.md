# OBS RTX Super Resolution

An Open Broadcaster Software (OBS) plugin to enable nVidia RTX Video Super Resolution features as an OBS filter.

https://blogs.nvidia.com/blog/2023/02/28/rtx-video-super-resolution/

## Installation

**Requirements:** Windows 10/11 64-bit, an NVIDIA RTX GPU (RTX 20 series or newer), OBS Studio, and the
[NVIDIA Video Effects SDK](https://www.nvidia.com/en-us/geforce/broadcasting/broadcast-sdk/resources/)
for your GPU architecture (Ada, Ampere, Turing or Blackwell).

1. Install OBS Studio.
2. Install the NVIDIA Video Effects SDK for your GPU. If Super Resolution fails with
   `NVCV_ERR_FILE`, the wrong architecture package is installed.
3. Close OBS if it is running.
4. Download `rtx-superresolution-1.3.0-windows-x64.zip` and extract it into `C:\ProgramData\obs-studio`.
   The result must be:
   ```
   C:\ProgramData\obs-studio\plugins\rtx-superresolution\rtx-superresolution.dll
   C:\ProgramData\obs-studio\plugins\rtx-superresolution\bin\64bit\rtx-superresolution.dll
   C:\ProgramData\obs-studio\plugins\rtx-superresolution\data\...
   ```
   OBS 33+ uses the DLL in the plugin root; OBS 32 uses the copy in `bin\64bit`. Keep both.
5. Start OBS and check `Tools → Plugin Manager`: `rtx-superresolution` must be listed without
   `Legacy` or `Error`.
6. Add the filter to a source: right-click the source → `Filters` → `+` → `NVIDIA Super Resolution`.

**Portable OBS 33+:** extract into `<OBS folder>` so the files land in
`<OBS folder>\plugins\rtx-superresolution`.

**Portable OBS 32:** copy `rtx-superresolution.dll` into `<OBS folder>\obs-plugins\64bit`
and the `data` folder into `<OBS folder>\data\obs-plugins\rtx-superresolution`.

If an older copy exists in `C:\Program Files\obs-studio`, delete
`obs-plugins\64bit\rtx-superresolution.dll` and `data\obs-plugins\rtx-superresolution`.

## Fixes and changes compared to main

This branch focuses on the plugin actually loading and working in current OBS releases.

### Bug fixes
- A fatal filter state is cleared when the filter settings change, so switching
  to a supported scale recovers without re-adding the filter.
- Missing-model errors (`NVCV_ERR_FILE`) show a dedicated message with the
  model path instead of the generic fatal error.
- `SetDllDirectory` is restored after loading the NVIDIA SDK instead of
  changing the DLL search path for the whole OBS process.
- Fixed uninitialized `cx_out`/`cy_out`, uninitialized `TCHAR` buffers, and
  pointer logging with `%X`.
- Fixed dangling `NvCVImage`/`gs_texture_t` pointers and a non-nulled
  `NvVFX_Handle` after destroy.
- Removed asynchronous filter destruction from internal error paths
  (use-after-free risk).
- Do not mark the initial render as done when the UNORM texrender failed to
  begin.
- `obs_log()` now checks allocation failure and uses the exact buffer size.

### Installation and packaging
- Install to the OBS 33+ third-party plugin layout
  (`C:\ProgramData\obs-studio\plugins\<plugin>\`) instead of the legacy
  `C:\Program Files\obs-studio\obs-plugins\64bit`.
- Ship the module in both the new root layout and `bin\64bit`, so OBS 30.2-32
  keep working.
- The installer now defaults to `C:\ProgramData\obs-studio`, runs in 64-bit
  mode, and removes copies left in the legacy locations.
- Fixed the project URL in `buildspec.json` and replaced the all-zero installer
  UUID with a real GUID.
- Removed the macOS `bundleId` and Swift formatting leftovers from this
  Windows-only project.

### Filter features
- Added `1.333x` to the Super Resolution and Upscaling scale lists.
- Added `Custom output resolution` with output width and height fields. Super
  Resolution still validates the requested size against NVIDIA's fixed model
  scales; Upscaling accepts any size that is not smaller than the input and
  keeps the aspect ratio.

### Build and test
- Qt6 is only downloaded when `ENABLE_QT=ON`.
- Added the `windows-vs18-x64` preset for Visual Studio 2026.
- Added `tests/test_scale_utils.c` and a `scale-utils-test` CTest target.
- Added a GitHub Actions Windows build workflow.
- Removed unused SDK proxy entry points and dead filter fields.

## Features:
  nVidia Artifact Reduction Filter pre-pass: https://docs.nvidia.com/deeplearning/maxine/vfx-sdk-programming-guide/index.html#artifact-red-filter  
  nVidia Super Resolution Filter: https://docs.nvidia.com/deeplearning/maxine/vfx-sdk-programming-guide/index.html#super-res-filter  
  nVidia Upscaling Filter: https://docs.nvidia.com/deeplearning/maxine/vfx-sdk-programming-guide/index.html#upscale-filter  

## Examples:
See the [Examples Gallery](https://github.com/Bemjo/OBS-RTX-SuperResolution-Gallery)  

## Prequisites:
* OBS version 29.1.2 or higher  
* An nVidia RTX GPU (2060 or better)  
* Windows. (Linux and MacOS are not supported currently.)  
* The nVidia Video Effects SDK for your GPU, this can be obtained here https://www.nvidia.com/en-us/geforce/broadcasting/broadcast-sdk/resources/  

![nVidia Video Effects SDK](docs/nvidia.png)

## Usage

1. Add a filter to a source.  
![Add Source Filter](docs/filter.png)  

2. Add NVIDIA Super Resolution.  
![Add SuperResolution Filter](docs/super_res.png)  

3. Select Upscaling Type.  
![Upscaling Type](docs/upscaler.png)  

4. Choose a scale that is valid for your source resolution.  
  * NOTE: Super Resolution has limits on the accepted resolutions of your source size, it cannot accept anything lower than 160x90, with the maximum limit defined by the scaling multiplier. Aspect ratios other than 16:9 are supported.  
  * Upscaling does not have these limits, any multiplier will work with any size input, limited only by your hardware.  
  * These are the only options available, as this is a limit of the nVidia VFX SDK. 4/3x is not supported. [See Table 1.](https://docs.nvidia.com/deeplearning/maxine/vfx-sdk-programming-guide/index.html#super-res-filter)  
![Scale Multiplier](docs/scale.png)  

5. Optional. Apply Artifact Reduction pre-pass and select AR Mode.  
  * NOTE: Artifact Reduction has more limited resolution ranged available to it - your sources cannot be smaller than 160x90 or larger than 1920x1080 if you wish to use Artifact Reduction. Other aspect ratios besides 16:9 are allowed.  
![Artifact Reduction](docs/ar.png)  

6. Click Verify Source Button.
  * If you get a white message, your source is being upscaled. You can also verify this visually in OBS if your source resizes in the scene.  
![Valid Source](docs/valid.png)  
  * If you get other messages, your source is NOT being upscaled. You will need to select a different scaling option, or apply a Scale/Aspect Ratio filter BEFORE this NVIDIA SuperResolution filter to resize your source before this filter has a chance to process it.  
![Invalid Source](docs/invalid.png)  

###  From the nVidia video fx sdk itself, here are some general recommendations
 ```
    If a video without encoding artifacts needs a fast resolution increase, use Upscale.
    If a video has no encoding artifacts, to increase the resolution, use SuperRes with mode 1 (strong) for greater enhancement.
    If a video has fewer encoding artifacts, to remove artifacts, use ArtifactReduction only with mode 0.
    If a video has more encoding artifacts, to remove artifacts, use ArtifactReduction only with mode 1.
    To increase the resolution of a video with encoding artifacts:
        For light artifacts, use SuperRes with mode 0 (weak).
        Otherwise, use ArtifactReduction followed by SuperRes with mode 1.
```

## Build System Configuration

See the [OBS Plugin Template](https://github.com/obsproject/obs-plugintemplate) for more information about the build system.

To create a build configuration, `cmake` needs to be installed on the system. The plugin template supports CMake presets using the `CMakePresets.json` file and ships with default presets:

Only Windows builds are supported.

* `windows-x64`
    * Windows 64-bit architecture
    * Defaults to Qt version `6`
    * Defaults to Visual Studio 17 2022
    * Defaults to Windows SDK version `10.0.18363.657`
* `windows-ci-x64`
    * Inherits from `windows-x64`
    * Enables compile warnings as error
* `windows-vs18-x64`
    * Inherits from `windows-x64`
    * Uses the Visual Studio 2026 generator

Presets can be either specified on the command line (`cmake --preset <PRESET>`) or via the associated select field in the CMake Windows GUI. Only presets appropriate for the current build host are available for selection.

Additional build system options are available to developers:

* `ENABLE_CCACHE`: Enables support for compilation speed-ups via ccache (enabled by default on macOS and Linux)
* `ENABLE_FRONTEND_API`: Adds OBS Frontend API support for interactions with OBS Studio frontend functionality (disabled by default)
* `ENABLE_QT`: Adds Qt6 support for custom user interface elements (disabled by default)

### Packaging
The install step writes the OBS 33+ plugin layout (`plugins/<plugin>/<plugin>.dll` and
`plugins/<plugin>/data`). Use a prefix matching the target OBS folder:

```
cmake --install build_x64 --config RelWithDebInfo --prefix "C:/ProgramData/obs-studio"
```

For a portable OBS, use the OBS installation folder as the prefix instead.

To build the Inno Setup installer, install into the folder its script expects:

```
cmake --install build_x64 --config RelWithDebInfo --prefix release/Package
```


