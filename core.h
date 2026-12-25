// Modified OP-XY port of Bark by midnight94. See LICENSE and UPSTREAM.md.
#pragma once
#include <opxy/hardware/AudioFormat.hpp>
#include "legacy/families.hpp"

namespace bark {
/// Per-note data. Keep the 2x oversampled block off the audio stack.
struct Voice {
    opxy::u32 state[53], stereo[256];
    bark_families::Voice classic;
    opxy::u32 steelPhase[2], steelEnergy;
    opxy::u32 events, edition, piano, contact, seed, velocity;
};
struct Shared {};
}
