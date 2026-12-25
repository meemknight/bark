#pragma once
#include <opxy_generated/bark/parameters.hpp>
#include <opxy/synth/Synth.hpp>
#include <opxy/ui/ParameterHeader.hpp>
#include <opxy/ui/PageHeader.hpp>

namespace bark {
struct DisplayState {
    opxy::draw::PageHeader header;
    opxy::u32 model, age, strike;
};
}
