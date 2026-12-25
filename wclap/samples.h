// The frames that bring the samples from the module to the page. The page asks once for each of its pictures
#pragma once

#include "wclap_juce/protocol.h"

constexpr uint8_t samplesWanted = juce::webclap::protocol::firstPluginType;      // page to module, empty
constexpr uint8_t samplesFrame = juce::webclap::protocol::firstPluginType + 1; // module to page: f64 sample rate, f32 samples
