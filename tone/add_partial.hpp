// Bark 32 by midnight94. Modified for OP-XY SDK 2. See LICENSE and UPSTREAM.md.
#pragma once
namespace bark::tone {
inline void add_partial(Block& ctx, u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u32 P1 = 0, P2 = 0, P4 = 0, R0 = 0, R1 = 0, R2 = 0, R3 = 0, R4 = 0, R6 = 0, R7 = 0, remaining = 0;
    u32 scratch[32]{};
    R0 = arg0;
    R1 = arg1;
    R2 = arg2;
    scratch[9] = arg3;
    scratch[10] = arg4;
    R7 = scratch[9];
    R4 = scratch[10];
    P1 = R0;
    remaining = 32u;
step1:
    P2 = (R1 >> 22u);
    R0 = R1 >> 7u;
    R0 = R0 & 32767u;
    R1 = R1 + R2;
    P1 = P1 + 16u;
    P4 = 272868u + (P2 << 1);
    R6 = signed16(bank[(P4) >> 1]);
    R3 = signed16(bank[(P4 + 2u) >> 1]);
    R3 = R3 - R6;
    R3 = R3 * R0;
    R3 = u32(i32(R3) >> 15u);
    ctx.stereo[(P1 - 16u) >> 2] = ((ctx.stereo[(P1 - 16u) >> 2]) + ((R3 + R6) * (u32(i32(R7) >> 12u))));
    R7 = R7 + R4;
    if (--remaining) goto step1;
    return;
}
}
