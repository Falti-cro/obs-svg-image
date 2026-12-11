# SVG Image

A native OBS Studio image source for loading SVG files.

## What it does

- Loads an SVG file from disk.
- Renders the SVG directly in OBS.
- Preserves transparency from the SVG.
- Uses the SVG's rendered dimensions as the source dimensions.

This is an SVG file source, not a browser source. It does not require HTML, JavaScript or WebView rendering.

## Requirements

- OBS Studio 28.1.2 or newer
- Windows x64

## Installation

Download the latest installer from [GitHub Releases](https://github.com/Falti-cro/obs-svg-image-source/releases):

**OBS-SVG-Image-Source-vX.Y.Z.zip**  
**SVG-Image-Setup-vX.Y.Z.exe**

Close OBS Studio before installing, then restart OBS.

## Build

The project uses CMake, C++17, the OBS Studio plugin API and LunaSVG. GitHub Actions builds the Windows x64 plugin ZIP package and setup installer. Tagged versions (vX.Y.Z) are published as GitHub Releases.

## License

The plugin is distributed under the license in this repository. LunaSVG is a separate upstream dependency; see its license for its terms.
