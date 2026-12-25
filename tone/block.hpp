// Bark 32 by midnight94. Modified for OP-XY SDK 2. See LICENSE and UPSTREAM.md.
#pragma once
#include <opxy/hardware/AudioFormat.hpp>
#include "bank.hpp"

namespace bark::tone {
using opxy::i32;
using opxy::u32;
using opxy::u16;

/// 128 stereo samples at 88.2 kHz per OP-XY callback. The key noise runs at 44.1 kHz.
struct Block {
    u32* voice;
    u32* stereo;
    u32 block[10], control[11];
    u16 key[64];
};

// The original kernels mix wrapping arithmetic with signed comparisons and shifts.
inline u32 minimum(u32 a, u32 b) { return i32(a)<i32(b)?a:b; }
inline u32 maximum(u32 a, u32 b) { return i32(a)>i32(b)?a:b; }
inline u32 magnitude(u32 a) { return i32(a)<0?-a:a; }
inline u32 signed16(u32 a) { return u32(i32(a<<16)>>16); }
inline u32 signed8(u32 a) { return u32(i32(a<<24)>>24); }
inline u32 bankWord(u32 offset) {
    return bank[offset/2] | (u32(bank[offset/2+1])<<16);
}
inline u32 read8(const u16* words,u32 offset) {
    return (words[offset/2] >> ((offset&1)*8)) & 255;
}
inline u32 get8(const u32* words,u32 offset) {
    return (words[offset/4] >> ((offset&3)*8)) & 255;
}
inline u32 get16(const u32* words,u32 offset) {
    return (words[offset/4] >> ((offset&2)*8)) & 65535;
}
inline void put8(u32* words,u32 offset,u32 value) {
    const u32 sh=(offset&3)*8;
    words[offset/4]=(words[offset/4]&~(255u<<sh))|((value&255u)<<sh);
}
inline void put16(u32* words,u32 offset,u32 value) {
    const u32 sh=(offset&2)*8;
    words[offset/4]=(words[offset/4]&~(65535u<<sh))|((value&65535u)<<sh);
}

/// Add one of midnight94's key-down or key-up transients. Negative time delays the onset.
inline void add_key(Block& ctx, u32 sample, u32, u32 time, u32 gain, u32 count) {
    const u32 first=i32(time)<0?-time:0;
    for (u32 i=first;i<count;++i) {
        const u32 value=signed16(bank[sample/2+time+i])*gain+262144u;
        ctx.key[i]=u16(ctx.key[i]+(i32(value)>>19));
    }
}
inline void key_sample(Block& ctx,u32 sample,u32 offset,u32 time,u32 gain,u32 count) {
    add_key(ctx,sample,offset,time,gain,count);
}
}
