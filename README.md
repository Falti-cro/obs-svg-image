# OBS SVG Image Source

Native OBS image source for standalone SVG files. The source appears in OBS as **SVG Image**.

## Scope

- Local, self-contained .svg files only
- Native OBS source with standard OBS transforms (position, scale, crop, rotation)
- Transparent SVG rendering
- No browser/WebView, external resources, or embedded raster assets in this version
- Windows x64; OBS Studio 28.1.2 is the CI build baseline

## Installation

Open the [GitHub Releases](https://github.com/Falti-cro/obs-svg-image/releases) page and download the latest **SVG-Image-Setup-vX.Y.Z.exe** installer. Close OBS Studio, run the installer, and restart OBS Studio.

## Build and versioning

C++17, CMake, OBS SDK/API, and LunaSVG. GitHub Actions caches the OBS 28.1.2 source checkout, the prepared OBS SDK/build dependencies, and LunaSVG separately. Every development build uploads a versioned installer artifact. Tagged versions (vX.Y.Z) are published as GitHub Releases with the installer attached.

Development builds use 0.2.0-dev; official releases use an explicit semantic version independent of the Actions run number.

## License

GPL-2.0-or-later. LunaSVG remains separately licensed under its upstream license.
