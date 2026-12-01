# Spaces Command for MetaModule

Separate build of the same source (`../src`) as a 4ms MetaModule plugin.
The VCV Rack build (`Makefile`, `.github/workflows/build.yml`) is unchanged.

## Build in CI
Push to GitHub: `.github/workflows/metamodule.yml` builds it and uploads
`SpacesCommand-vX.Y.Z.mmplugin` as an artifact (tag a `v*` release to attach it
to the release). Put the `.mmplugin` in a `metamodule-plugins` folder on the
MetaModule's SD card or USB drive (as in the 4ms example plugins' install steps).

## Build locally
Needs cmake >= 3.22, ninja, and `arm-none-eabi-gcc` 12.2/12.3/15.3.

    git clone --recursive https://github.com/4ms/metamodule-plugin-sdk ../metamodule-plugin-sdk
    cmake -S metamodule -B build -G Ninja \
      -DMETAMODULE_SDK_DIR=$(pwd)/../metamodule-plugin-sdk \
      -DINSTALL_DIR=$(pwd)/metamodule-plugins
    cmake --build build

## What differs from the Rack version
Only widgets (see `mm_widgets.hpp`); the module/DSP code is shared. MetaModule
draws knobs/buttons/faders/lights itself, so the custom NanoVG widgets are swapped
for ones built the same way as skyline-mm (proven on hardware): sliders and jacks
are `app::SvgSlider`/`app::SvgPort` using SVGs bundled with the plugin
(`svg/*.svg`, pre-rendered to `assets/*.png`), buttons are `VCVButton` with a separate
light, knobs are `SvgKnob` with bundled art (original size, dark body).

Cosmetic differences on device: FEEL knobs show the param value (not the live scene
blend), RATE isn't BPM-snapped, knobs are the original size, and the fader-cap step LEDs, A/B
letters, OCT +/- glyphs and Intel depth gauges are not drawn. The panel PNG in
`assets/` is rendered from `res/SpacesCommand.svg` at 240px height (re-render if you
change the panel); the slider/jack PNGs are rendered from `metamodule/svg/`.
