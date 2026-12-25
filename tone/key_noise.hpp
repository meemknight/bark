// Bark 32 by midnight94. Modified for OP-XY SDK 2. See LICENSE and UPSTREAM.md.
#pragma once
namespace bark::tone {
inline void key_noise(Block& ctx, u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    bool CC = false;
    u32 P2 = 0, P4 = 0, P5 = 0, R0 = 0, R1 = 0, R2 = 0, R3 = 0, R4 = 0, R5 = 0, R6 = 0, R7 = 0;
    u32 scratch[32]{};
    R0 = arg0;
    R1 = arg1;
    R2 = arg2;
    scratch[15] = arg3;
    scratch[16] = arg4;
    scratch[17] = arg5;
    P5 = R0;
    P4 = R1;
    R0 = ctx.block[9];
    R1 = R0 & 1u;
    CC = R1 == 0u;
    R7 = scratch[16];
    R6 = R0 & 2u;
    if (CC) goto step7;
    R3 = get8(ctx.block, 35u);
    CC = R3 <= 127u;
    if (!CC) R3 = 127u;
    CC = P4 == 3u;
    put8(ctx.voice, P5 + 12u, R3);
    if (CC) goto step14;
    put8(ctx.voice, P5 + 13u, 0u);
    put8(ctx.voice, P5 + 14u, 0u);
    put16(ctx.voice, P5 + 6u, 0u);
    CC = i32(R2) <= i32(50u);
    if (CC) goto step15;
    CC = P4 == 2u;
    R4 = ctx.voice[(P5 + 8u) >> 2];
    if (!CC) R1 = 3u;
step1:
    R0 = 127u - R3;
    R0 = R0 * R1;
    R1 = R4 >> 19u;
    R1 = R1 & 63u;
    R0 = R0 >> 1u;
    R0 = R0 + R1;
    R1 = R2;
    R1 = R1 + u32(-50);
    P2 = R1;
    R1 = R1 * R1;
    R0 = -R0;
    R5 = (P2 + (P2 << 1));
    put16(ctx.voice, P5, R0);
    R0 = R5 << 4u;
    R0 = R0 - R5;
    R1 = (R1 << 4u) + R1;
    R3 = R3 * 178u;
    R1 = u32(i32(R1) >> 4u);
    R0 = R0 << 4u;
    R0 = R0 - R1;
    R0 = R0 * (R3 + 9830u);
    R1 = R4 & 4095u;
    R0 = u32(i32(R0) >> 15u);
    R0 = R0 * (R1 + 30600u);
    CC = R6 == 0u;
    R0 = u32(i32(R0) >> 15u);
    put16(ctx.voice, P5 + 2u, R0);
    if (CC) goto step4;
step2:
    put8(ctx.voice, P5 + 14u, 1u);
    CC = i32(R2) <= i32(50u);
    if (CC) goto step3;
    R2 = R2 + u32(-50);
    P2 = R2;
    R2 = R2 * R2;
    R1 = ctx.voice[(P5 + 8u) >> 2];
    R3 = (P2 + (P2 << 1));
    R0 = R3 << 4u;
    R0 = R0 - R3;
    R2 = (R2 << 4u) + R2;
    R2 = u32(i32(R2) >> 4u);
    R0 = R0 << 4u;
    R0 = R0 - R2;
    R0 = R0 * ((((get8(ctx.voice, P5 + 12u)) & 65535u) * (106u & 65535u)) + 19005u);
    R2 = R1 << 9u;
    R2 = R2 >> 20u;
    R0 = u32(i32(R0) >> 15u);
    R0 = R0 * (R2 + 30600u);
    R0 = u32(i32(R0) >> 15u);
    put16(ctx.voice, P5 + 6u, R0);
    R1 = R1 >> 24u;
    R1 = R1 & 127u;
    R1 = -R1;
    put16(ctx.voice, P5 + 4u, R1);
step3:
    R0 = signed16(get16(ctx.voice, P5 + 2u));
step4:
    R1 = R0 & 65535u;
    CC = R1 == 0u;
    if (CC) goto step5;
    R0 = signed16(get16(ctx.voice, P5));
    R2 = signed16(R0);
    R0 = R7 + R0;
    put16(ctx.voice, P5, R0);
    R6 = R2 + R7;
    CC = i32(R6) <= i32(64u);
    if (!CC) goto step16;
step5:
    R1 = get16(ctx.voice, P5 + 6u);
    CC = R1 == 0u;
    if (!CC) goto step8;
step6:
    return;
step7:
    CC = R6 == 0u;
    if (CC) goto step3;
    CC = (get8(ctx.voice, P5 + 14u)) == 0u;
    if (!CC) goto step3;
    goto step2;
step8:
    R0 = signed16(get16(ctx.voice, P5 + 4u));
    R2 = signed16(R0);
    R0 = R7 + R0;
    put16(ctx.voice, P5 + 4u, R0);
    R6 = R2 + R7;
    CC = i32(R6) <= i32(64u);
    if (CC) goto step6;
    R4 = 0u;
step9:
    CC = P4 == 3u;
    if (CC) goto step21;
step10:
    R3 = (P4 << 2u);
    R3 = R3 + 2u;
step11:
    R0 = (((ctx.voice[(P5 + 8u) >> 2]) & 64u) != 0u);
    R0 = R0 + R3;
    R0 = R0 << 12u;
    CC = (R4 & 1u) == 0u;
    scratch[3] = R1;
    R0 = 0u + R0;
    scratch[4] = R7;
    R1 = scratch[17];
    if (CC) goto step20;
    add_key(ctx, R0, R1, R2, scratch[3], scratch[4]);
    CC = i32(R6) <= i32(1983u);
    if (CC) goto step13;
step12:
    put16(ctx.voice, P5 + 6u, 0u);
step13:
    return;
step14:
    CC = ctx.block[7] <= 88215897u;
    if (CC) goto step18;
    put8(ctx.voice, P5 + 13u, 1u);
    put8(ctx.voice, P5 + 14u, 0u);
    CC = i32(R2) <= i32(50u);
    put16(ctx.voice, P5 + 6u, 0u);
    if (!CC) goto step19;
step15:
    CC = R6 == 0u;
    put16(ctx.voice, P5 + 2u, 0u);
    if (CC) goto step5;
    put8(ctx.voice, P5 + 14u, 1u);
    goto step3;
step16:
    P2 = (1u & (ctx.voice[(P5 + 8u) >> 2]));
    scratch[3] = R1;
    scratch[4] = R7;
    R0 = (P2 + (P4 << 2));
    R0 = R0 << 12u;
    R0 = 0u + R0;
    R1 = scratch[17];
    key_sample(ctx, R0, R1, R2, scratch[3], scratch[4]);
    CC = i32(R6) <= i32(1983u);
    if (CC) goto step22;
    R1 = get16(ctx.voice, P5 + 6u);
    CC = R1 == 0u;
    put16(ctx.voice, P5 + 2u, 0u);
    if (CC) goto step13;
step17:
    R0 = signed16(get16(ctx.voice, P5 + 4u));
    R2 = signed16(R0);
    R0 = R7 + R0;
    put16(ctx.voice, P5 + 4u, R0);
    R6 = R7 + R2;
    CC = i32(R6) <= i32(64u);
    if (CC) goto step13;
    R4 = 1u;
    goto step9;
step18:
    put8(ctx.voice, P5 + 13u, 0u);
    put8(ctx.voice, P5 + 14u, 0u);
    put16(ctx.voice, P5 + 6u, 0u);
    CC = i32(R2) <= i32(50u);
    if (CC) goto step15;
step19:
    R1 = 3u;
    R4 = ctx.voice[(P5 + 8u) >> 2];
    goto step1;
step20:
    key_sample(ctx, R0, R1, R2, scratch[3], scratch[4]);
    CC = i32(R6) <= i32(1983u);
    if (!CC) goto step12;
    goto step13;
step21:
    CC = (get8(ctx.voice, P5 + 13u)) == 0u;
    if (CC) goto step10;
    R3 = 24u;
    goto step11;
step22:
    R1 = get16(ctx.voice, P5 + 6u);
    CC = R1 == 0u;
    if (CC) goto step13;
    goto step17;
}
}
