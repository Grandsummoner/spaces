#pragma once
// MetaModule-only widget substitutes for Spaces Command.
//
// Only included when building with -DMETAMODULE (see CMakeLists.txt in this
// folder). The VCV Rack build never sees this file.
//
// Why: on MetaModule, Param/Jack/Light widgets are drawn by the device's own
// engine, not by NanoVG, so the custom draw() code in the Rack widgets
// (MorphKnob, SquareButton, VFaderHandle, ...) would never render. Each class
// below keeps the SAME NAME and the SAME public fields the widget-construction
// code in SpacesCommand.cpp already sets, but derives from a stock Rack
// component that the MetaModule adaptor knows how to map to a native element.
//
// Known visual/behavioural differences on device (cosmetic only, the DSP is
// identical):
//  - FEEL knobs show the param value, not the live scene-blend (displayValuePtr
//    is accepted and ignored). RATE is not snapped to whole BPM (quantizeSteps
//    is accepted and ignored).
//  - Button/fader accent colours are the stock light colour, not per-button.
//  - Faders/crossfader use the stock slider artwork.
//  - A/B letters, OCT +/-, and the Intel depth-gauge arcs are not drawn.
#include "plugin.hpp"

struct MorphKnob : RoundSmallBlackKnob {
	float* displayValuePtr = nullptr;  // ignored on MetaModule
	int quantizeSteps = 0;             // ignored on MetaModule
	int numTicks = 0;                  // ignored on MetaModule
};

// Momentary button with an attached light (the light shows the latched /
// flash state the module computes). Light is bound in the
// addParam() overloads below, because createParamCentered<> doesn't do it.
struct SquareButton : componentlibrary::VCVLightBezel<componentlibrary::BlueLight> {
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

struct AutoSpeedButton : componentlibrary::VCVLightBezel<componentlibrary::WhiteLight> {
	Module* mod = nullptr;
	int lightId = -1;
	NVGcolor color{};
};

struct AutoModeButton : componentlibrary::VCVBezel {
	SpacesCommand* mod = nullptr;
};

struct HCrossfaderHandle : componentlibrary::VCVSliderHorizontal {
	float trackX0Px = 0.f, trackX1Px = 0.f;  // ignored on MetaModule
	float centerY = 0.f;                      // ignored on MetaModule
};

// Vertical fader with the step-position LED attached to it.
struct VFaderHandle : componentlibrary::VCVLightSlider<componentlibrary::BlueLight> {
	float trackY0Px = 0.f, trackY1Px = 0.f;  // ignored on MetaModule
	float centerX = 0.f;                      // ignored on MetaModule
	float* displayValuePtr = nullptr;         // ignored on MetaModule
	bool dragging = false;
	Module* mod = nullptr;
	int lightId = -1;
};

// Pulled into SpacesCommandWidget (see SpacesCommand.cpp). Binds each custom
// widget's light to the module light the construction code asked for, then
// hands it to the stock addParam() the MetaModule adaptor understands.
#define MM_WIDGET_ADDPARAM_OVERLOADS \
	using ModuleWidget::addParam; \
	void addParam(SquareButton* b) { \
		b->getLight()->module = b->mod; \
		b->getLight()->firstLightId = b->lightId; \
		ModuleWidget::addParam(static_cast<componentlibrary::VCVLightBezel<componentlibrary::BlueLight>*>(b)); \
	} \
	void addParam(AutoSpeedButton* b) { \
		b->getLight()->module = b->mod; \
		b->getLight()->firstLightId = b->lightId; \
		ModuleWidget::addParam(static_cast<componentlibrary::VCVLightBezel<componentlibrary::WhiteLight>*>(b)); \
	} \
	void addParam(VFaderHandle* f) { \
		f->getLight()->module = f->mod; \
		f->getLight()->firstLightId = f->lightId; \
		ModuleWidget::addParam(static_cast<componentlibrary::LightSlider<componentlibrary::VCVSlider, componentlibrary::VCVSliderLight<componentlibrary::BlueLight>>*>(f)); \
	}
