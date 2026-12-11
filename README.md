# OBS SVG Image Source

Native OBS image source for standalone SVG files.

## v1 scope
- Local, self-contained .svg files only
- Native OBS source with standard OBS transforms (position, scale, crop, rotation)
- Transparent SVG rendering
- No browser/WebView, external resources, or embedded raster assets in v1
- Windows x64; target compatibility: OBS Studio 28 and later

## Installation
Download and run `setup.exe`. The installer detects the OBS Studio installation folder when possible and lets you select it manually. It installs the 64-bit plugin DLL into the OBS plugin directory.

## Build
C++17, CMake, OBS SDK/API, and LunaSVG. GitHub Actions caches the OBS 28.1.2 source checkout (including recursive submodules), the prepared OBS SDK/build dependencies, and LunaSVG separately. Versioned keys allow targeted cache invalidation.

The CI build uses OBS 28.1.2 as its baseline. Compatibility with OBS 28+ still needs runtime verification on later OBS releases.

## Status
Initial native SVG source implementation. Windows CI builds the plugin and packages it as `setup.exe`.

## License
GPL-2.0-or-later. LunaSVG remains separately licensed under its upstream license.