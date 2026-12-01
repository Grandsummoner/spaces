#pragma once
// MetaModule-only widget substitutes for Spaces Command.
//
// Only included when building with -DMETAMODULE (see CMakeLists.txt in this
// folder). The VCV Rack build never sees this file.
//
// Why: on MetaModule, Param/Jack/Light widgets are drawn by the device's own
// engine, not by NanoVG, so the custom draw() code in the Rack widgets
// would never render. Each class below keeps the SAME NAME and the SAME public
// fields the widget-construction code in SpacesCommand.cpp already sets, but
// derives from a base class the MetaModule adaptor recognises.
//
// This follows the pattern already proven on hardware by skyline-mm:
//  - sliders are app::SvgSlider with BOTH setBackgroundSvg() and setHandleSvg()
//    called, using SVGs bundled with this plugin (asset::plugin), never the
//    stock VCVSliderHorizontal (it never sets a handle SVG);
//  - jacks are app::SvgPort with a bundled SVG instead of PJ301MPort;
//  - buttons are plain VCVButton, with the light added as a separate child;
//  - knobs are bundled-SVG knob.
//
// Known visual/behavioural differences on device (cosmetic only, the DSP is
// identical):
//  - FEEL knobs show the param value, not the live scene-blend; RATE is not
//    snapped to whole BPM; knobs are bundled SvgKnob art at the original sizes.
//  - Buttons/faders use stock/simple artwork; the 8 step-position LEDs on the
//    fader caps, the A/B letters, OCT +/- glyphs and the Intel depth-gauge
//    arcs are not drawn.
#include "plugin.hpp"

using namespace rack::componentlibrary;

// ---- Knobs ---------------------------------------------------------------
struct MorphKnob : app::SvgKnob {
	float* displayValuePtr = nullptr;  // ignored on MetaModule
	int quantizeSteps = 0;             // ignored on MetaModule
	int numTicks = 0;                  // ignored on MetaModule
	MorphKnob() {
		minAngle = -0.75f * (float) M_PI;
		maxAngle = 0.75f * (float) M_PI;
		setSvg(APP->window->loadSvg(asset::plugin(pluginInstance, "res/SpacesKnob.svg")));
	}
};
struct SpacesTrim : app::SvgKnob {
	SpacesTrim() {
		minAngle = -0.75f * (float) M_PI;
		maxAngle = 0.75f * (float) M_PI;
		setSvg(APP->window->loadSvg(asset::plugin(pluginInstance, "res/SpacesTrim.svg")));
	}
};
#define Trimpot SpacesTrim

// ---- Jacks ---------------------------------------------------------------
struct SpacesPort : app::SvgPort {
	SpacesPort() {
		setSvg(APP->window->loadSvg(asset::plugin(pluginInstance, "res/SpacesJack.svg")));
	}
};
#define PJ301MPort SpacesPort

// ---- Buttons (VCVButton + separate light, added in addParam overloads) ----
struct SquareButton : VCVButton {
	Module* mod = nullptr;
	int lightId = -1;
	NVGcolor litColor{};
	NVGcolor unlitColor{};
	NVGcolor litLetterColor{};
	NVGcolor unlitLetterColor{};
	std::string letter;
};

struct OctBiasButton : SquareButton {
	bool isPlus = false;
};

struct AutoSpeedButton : VCVButton {
	Module* mod = nullptr;
	int lightId = -1;
	NVGcolor color{};
};

struct AutoModeButton : VCVButton {
	SpacesCommand* mod = nullptr;
};

// ---- Sliders (bundled SVGs, background AND handle both set) ---------------
// Rack-px geometry (1 mm = 2.9528 px); the adaptor scales to the device.
struct VFaderHandle : app::SvgSlider {
	static constexpr float TW = 5.f, HW = 23.62f, HH = 10.33f, L = 79.72f;
	float trackY0Px = 0.f, trackY1Px = 0.f;  // ignored on MetaModule
	float centerX = 0.f;                      // ignored on MetaModule
	float* displayValuePtr = nullptr;         // ignored on MetaModule
	bool dragging = false;                    // unused
	Module* mod = nullptr;                    // unused (no step LED on device)
	int lightId = -1;                         // unused

	VFaderHandle() {
		setBackgroundSvg(APP->window->loadSvg(asset::plugin(pluginInstance, "res/SpacesFaderBg.svg")));
		setHandleSvg(APP->window->loadSvg(asset::plugin(pluginInstance, "res/SpacesFaderHandle.svg")));
		background->box.size = Vec(TW, L);
		background->box.pos = Vec((HW - TW) / 2.f, 0.f);
		handle->box.size = Vec(HW, HH);
		setHandlePosCentered(Vec(HW / 2.f, L - HH / 2.f),   // value 0 -> bottom
		                     Vec(HW / 2.f, HH / 2.f));      // value 1 -> top
		box.size = Vec(HW, L);
		fb->box.size = box.size;
		fb->setDirty();
	}
};

struct HCrossfaderHandle : app::SvgSlider {
	static constexpr float TW = 5.f, HW = 26.58f, H = 17.42f, L = 130.13f;
	float trackX0Px = 0.f, trackX1Px = 0.f;  // ignored on MetaModule
	float centerY = 0.f;                      // ignored on MetaModule

	HCrossfaderHandle() {
		horizontal = true;
		setBackgroundSvg(APP->window->loadSvg(asset::plugin(pluginInstance, "res/SpacesXfBg.svg")));
		setHandleSvg(APP->window->loadSvg(asset::plugin(pluginInstance, "res/SpacesXfHandle.svg")));
		background->box.size = Vec(L, TW);
		background->box.pos = Vec(0.f, (H - TW) / 2.f);
		handle->box.size = Vec(HW, H);
		setHandlePosCentered(Vec(HW / 2.f, H / 2.f),        // value 0 -> left
		                     Vec(L - HW / 2.f, H / 2.f));   // value 1 -> right
		box.size = Vec(L, H);
		fb->box.size = box.size;
		fb->setDirty();
	}
};

// Pulled into SpacesCommandWidget (see SpacesCommand.cpp). Adds each button's
// light as a separate child at the button's centre (same as skyline-mm), then
// hands the button itself to the stock addParam().
#define MM_WIDGET_ADDPARAM_OVERLOADS \
	using ModuleWidget::addParam; \
	void addParam(SquareButton* b) { \
		ModuleWidget::addParam(static_cast<app::SvgSwitch*>(b)); \
		if (b->lightId >= 0) \
			addChild(createLightCentered<MediumSimpleLight<BlueLight>>( \
				b->box.pos.plus(b->box.size.div(2.f)), b->mod, b->lightId)); \
	} \
	void addParam(OctBiasButton* b) { addParam(static_cast<SquareButton*>(b)); } \
	void addParam(AutoSpeedButton* b) { \
		ModuleWidget::addParam(static_cast<app::SvgSwitch*>(b)); \
		if (b->lightId >= 0) \
			addChild(createLightCentered<MediumSimpleLight<WhiteLight>>( \
				b->box.pos.plus(b->box.size.div(2.f)), b->mod, b->lightId)); \
	}
