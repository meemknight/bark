// Bark by midnight94, modified for OP-XY SDK 2. See LICENSE and UPSTREAM.md.
#include "core.h"
#include <opxy_generated/bark/parameters.hpp>
#include "tone/block.hpp"
#include "tone/key_noise.hpp"
#include "tone/strike_strings.hpp"
#include "tone/string_envelopes.hpp"
#include "tone/strings.hpp"
#include "tone/reed_envelopes.hpp"
#include "tone/reeds.hpp"
#include "tone/tine_envelopes.hpp"
#include "tone/tine_partial.hpp"
#include "tone/add_partial.hpp"
#include "tone/tine_mix.hpp"
#include "tone/tines.hpp"

namespace bark {
using opxy::i32;
using opxy::u32;
using params::Values;

inline void start(Voice& v, Shared&, u32 owner) {
    v.events = 5; // Begin with a fresh resonator, even when reusing the owner.
    v.seed += 0x9e3779b9u + owner;
    v.steelPhase[0] = v.steelPhase[1] = v.steelEnergy = 0;
    v.classic.wag = 0;
}
inline void initialize(Voice& v, Shared& s, u32 owner) {
    v.seed = 0;
    start(v, s, owner);
}
inline void release(Voice& v, Shared&, u32) { v.events |= 2; }
inline void destroy(Voice&, Shared&, u32) {}

namespace {
inline i32 word(opxy::parameters::NormalizedValue value) { return value.toQ31() >> 16; }

/// Recover one 44.1 kHz frame from two Field frames. Leave 6 dB for the host.
inline void downsample(const u32* data, opxy::Output out) {
    for (unsigned i = 0; i < opxy::block_frames; ++i) {
        const auto* pair = data + 4*i;
        out[2*i]   = (i32(pair[0]) >> 2) + (i32(pair[2]) >> 2);
        out[2*i+1] = (i32(pair[1]) >> 2) + (i32(pair[3]) >> 2);
    }
}

/// 32 uses a different parameter packing for the tine, reed and string families.
/// The model is latched at note-on. Each family owns its attack, pickup and release.
inline void current(Voice& v, const Values& p, u32 step) {
    const u32 model = v.piano;
    const u32 stereo = u32(p.motion());
    const u32 rig = u32(p.rig());
    const i32 touch = word(p.touch()) - 16384;
    const i32 vel = i32(v.velocity);
    const i32 curve = touch > 0 && vel >= 64 ? -(((vel - 64) * 10923) >> 15) : (64 - vel)*2;
    const i32 strength = bark_families::clamp(vel + ((curve*touch) >> 15), 1, 127);
    const i32 adjust = (vel < 8 ? 21760 : vel <= 71 ? (72 - vel)*340 : 0)
                       - (vel > 94 ? (vel - 94)*100 : 0);
    const u32 trim = u32(32768 + ((adjust*touch) >> 15));
    const u32 decay = word(p.decay());
    const i32 mechanics = (word(p.mechanics())*99 + 16383) / 32767;
    const u32 noise = mechanics > 49 ? 32768u : (u32(mechanics)*167772u + 128) >> 8;

    tone::Block ctx{v.state, v.stereo, {}, {}, {}};
    ctx.block[7] = step;
    ctx.block[8] = u32(strength) << 24;
    ctx.block[9] = v.events;
    auto* a = ctx.control;
    a[0] = word(p.bite());
    a[1] = word(p.voicing());
    a[2] = word(p.drive());
    a[3] = word(p.tremolo());
    a[4] = 16384;
    a[5] = decay;
    a[7] = word(p.rate());
    a[8] = u32(p.mallet());
    a[9] = trim;
    a[10] = 49152u - decay;

    if (v.events & 1) {
        v.state[49] = v.state[50] = v.state[52] = 0;
        v.state[51] = (v.seed + 761u*step) ^ (v.seed >> 16);
    }
    if (mechanics > 50 || v.state[49] || v.state[50])
        tone::key_noise(ctx, 196, model, mechanics, 0, 64, 0);

    if (model == 2 || model == 3) {
        a[4] = (model == 3 ? 20480 : 4096) + (((1u-stereo)*4u + rig) << 8);
        a[6] = 16549;
        tone::strings(ctx, 0, 0, noise);
    } else {
        const u32 config = model == 4 ? 48 + rig : rig*16 + (model == 5);
        a[6] = 128 + ((stereo*64 + config) << 8);
        if (model == 1 || model == 5) {
            a[5] = decay ? 32768 - decay : 32767;
            tone::reeds(ctx, 0, 0, noise);
        } else {
            tone::tines(ctx, 0, 0, noise);
        }
    }
}

/// Original 10/17 oscillator and contacts. Word order on the Field was Color, Strike, Bark, Tremolo.
inline void legacy(Voice& v, const Values& p, u32 step) {
    using namespace bark_families;
    const i32 words[] = {word(p.voicing())*65536, word(p.drive())*65536,
                         word(p.bite())*65536, word(p.tremolo())*65536};
    auto* data = reinterpret_cast<i32*>(v.stereo);
    bark_families::render(v.classic, data, step, words, v.piano, v.contact);
    if (v.edition == 1 && v.contact == 2 && v.steelEnergy) {
        const i32 prior = i32(v.steelEnergy);
        const i32 next = (prior*30280) >> 15;
        i32 energy = prior*128;
        for (u32 i=0; i<128; ++i) {
            const i32 a = sine(v.steelPhase[0]);
            const i32 b = sine(v.steelPhase[1]);
            const i32 ring = mul((a+((b*5)>>3))>>1,energy>>7);
            const i32 attack = mul(ring,1024+(words[1]>>19))*65536;
            data[i*2] += attack;
            data[i*2+1] += attack;
            energy += next-prior;
            v.steelPhase[0] += 155826563u+(step>>1);
            v.steelPhase[1] += 241052588u+(step>>2);
        }
        v.steelEnergy = u32(next);
    }
}
} // namespace

inline void render(Voice& v, Shared&, u32, opxy::Output out, opxy::Parameters parameters, opxy::Pitch pitch) {
    const Values p{parameters};
    if (v.events & 1) {
        v.edition = u32(p.edition());
        v.piano = u32(p.piano());
        v.velocity = 1u + ((u32(word(p.velocity()))*126u+16383u)/32767u);
        if (v.edition) {
            if (v.piano >= 4) v.piano -= 4;
            const u32 contacts[] = {0, 1, 3, 2};
            v.contact = contacts[u32(p.mallet())];
            v.steelEnergy = v.velocity*v.velocity;
            v.classic.edition = v.edition == 1 ? 17 : 10;
            bark_families::start(v.classic);
        }
    }
    // A Field block has one phase increment at double the XY sample rate.
    u32 step = 0;
    for (u32 i=0; i<opxy::block_frames; ++i) step += pitch[i] >> 7;
    if (v.edition) legacy(v,p,step);
    else current(v,p,step);
    downsample(v.stereo,out);
    v.events = 0;
}
}
