// Bark 32 by midnight94. Modified for OP-XY SDK 2. See LICENSE and UPSTREAM.md.
#pragma once
namespace bark::tone {
inline void reed_envelopes(Block& ctx, u32, u32, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    bool CC = false;
    u32 FP = 0, I0 = 0, I1 = 0, I2 = 0, P0 = 0, P1 = 0, P3 = 0, P4 = 0, P5 = 0, R0 = 0, R1 = 0, R2 = 0, R3 = 0, R4 = 0, R5 = 0, R6 = 0, R7 = 0;
    u32 scratch[32]{};
    R2 = arg2;
    scratch[11] = arg3;
    scratch[12] = arg4;
    scratch[13] = arg5;
    scratch[14] = arg6;
    FP = R2;
    R5 = ctx.voice[13];
    CC = R5 == 0u;
    P0 = scratch[13];
    R6 = ctx.voice[7];
    R1 = ctx.voice[6];
    if (CC) goto step1;
    CC = i32(R5) <= i32(18u);
    if (CC) goto step26;
step1:
    R0 = ctx.control[5];
    R0 = minimum(R0, 32767u);
    R0 = maximum(R0, 0u);
    R7 = u32(i32(R6) >> 2u);
    R7 = R7 + 96u;
    R3 = u32(i32(R0) >> 9u);
    R3 = R7 + R3;
    R3 = R3 * R5;
    R3 = R3 * ctx.control[10];
    R7 = R6;
    R7 = R7 * R6;
    CC = R1 == 0u;
    R3 = u32(i32(R3) >> 15u);
    R7 = u32(i32(R7) >> 8u);
    if (CC) goto step21;
    R6 = R7;
    R6 = R6 + 29u;
step2:
    R0 = R0 * R0;
    R0 = u32(i32(R0) >> 15u);
    R0 = R0 + 11400u;
    R0 = R0 * R6;
    R5 = ctx.voice[9];
    R2 = u32(i32(R0) >> 14u);
    CC = i32(R5) <= i32(0u);
    P5 = R2;
    R4 = R2 + R3;
    if (CC) goto step29;
    R6 = u32(i32((((u32(i32(R5) >> 8u)) & 255u) * R4)) >> 8u);
    R7 = u32(i32(R5) >> 16u);
    R7 = R7 * R4;
    R7 = R6 + R7;
    CC = R7 == 0u;
    if (CC) goto step24;
step3:
    R7 = R5 - R7;
    I1 = (u32(i32(R7) >> 12u));
step4:
    CC = R1 == 0u;
    ctx.voice[9] = R7;
    R6 = ctx.voice[41];
    if (!CC) goto step5;
    R4 = ((u32(i32(R0) >> 15u)) + P5) + R3;
step5:
    CC = i32(R6) <= i32(0u);
    if (CC) goto step33;
    R7 = u32(i32(R6) >> 8u);
    R0 = R3 + R4;
    R7 = R7 & 255u;
    R7 = R7 * R0;
    R0 = R0 * (u32(i32(R6) >> 16u));
    R0 = (u32(i32(R7) >> 8u)) + R0;
    CC = R0 == 0u;
    if (CC) goto step25;
step6:
    R0 = R6 - R0;
    I2 = (u32(i32(R0) >> 12u));
step7:
    CC = R1 == 0u;
    ctx.voice[41] = R0;
    R7 = ctx.voice[10];
    R0 = 352u;
    if (CC) R0 = 682u;
    CC = i32(R7) <= i32(0u);
    if (CC) goto step34;
    R3 = R0 + R3;
    R0 = u32(i32(R7) >> 8u);
    R0 = R0 & 255u;
    R0 = R0 * R3;
    R3 = R3 * (u32(i32(R7) >> 16u));
    R3 = (u32(i32(R0) >> 8u)) + R3;
    CC = R3 == 0u;
    if (CC) goto step23;
step8:
    R3 = R7 - R3;
    R4 = u32(i32(R3) >> 12u);
    I0 = (u32(i32((R4 * R4)) >> 15u));
step9:
    P3 = ctx.voice[40];
    P5 = ctx.voice[8];
    CC = R1 == 0u;
    P4 = 7090u;
    if (!CC) P4 = 4910u;
    P3 = P4 + P3;
    R7 = P5;
    R7 = R7 << 4u;
    R6 = P3;
    R6 = R6 + R7;
    R6 = minimum(R6, 32767u);
    ctx.voice[10] = R3;
    R6 = maximum(R6, 0u);
    ctx.voice[40] = R6;
    R5 = minimum(ctx.control[0], 32767u);
    R0 = ctx.voice[43];
    R5 = maximum(R5, 0u);
    R5 = R5 - R0;
    CC = i32(R5) <= i32(0u);
    if (CC) goto step28;
    R0 = R0 + ((u32(i32(R5) >> 3u)) + 1u);
step10:
    R2 = I2;
    R7 = R0 + 17470u;
    R7 = R7 * R2;
    R7 = u32(i32(R7) >> 15u);
    R7 = minimum(R7, 39700u);
    ctx.voice[43] = R0;
    R7 = maximum(R7, 0u);
    R5 = minimum(ctx.control[1], 32767u);
    R5 = maximum(R5, 0u);
    R5 = R5 + 19420u;
    R5 = R5 * R7;
    CC = R1 == 0u;
    R5 = u32(i32(R5) >> 15u);
    R5 = minimum(R5, 47000u);
    if (CC) goto step20;
    R7 = (u32(i32(R3) >> 15u)) + 29600u;
step11:
    R7 = R7 * R5;
    R0 = u32(i32(R0) >> 11u);
    R7 = u32(i32(R7) >> 15u);
    R0 = R0 + 26u;
    R2 = P5;
    R7 = minimum(R7, 32767u);
    R0 = R0 * R2;
    R7 = maximum(R7, 0u);
    R6 = R6 * I1;
    R0 = R0 * I0;
    R0 = u32(i32(R0) >> 15u);
    R0 = R0 * R4;
    CC = FP <= 85000000u;
    R6 = u32(i32(R6) >> 15u);
    R0 = u32(i32(R0) >> 15u);
    if (CC) goto step19;
    R4 = 32767u - ((FP + 0xfaef00c0u) >> 10u);
    CC = i32(R4) < i32(0u);
    if (CC) goto step44;
step12:
    R2 = u32(i32((R7 * R4)) >> 15u);
    R3 = R2 + u32(-16384);
    R3 = maximum(R3, 0u);
    R2 = 16384u - R2;
    R2 = maximum(R2, 0u);
    R5 = 16384u - R3;
    R5 = R5 - R2;
    R5 = R5 * R6;
    R3 = R3 * R6;
    R0 = R0 * R4;
    R5 = u32(i32(R5) >> 14u);
    R3 = u32(i32(R3) >> 14u);
    R0 = u32(i32(R0) >> 15u);
step13:
    ctx.voice[18] = ((u32(i32((R6 * R2)) >> 14u)) - (u32(i32(ctx.voice[14]) >> 5u)));
    R7 = u32(i32(ctx.voice[15]) >> 5u);
    R3 = R3 - (u32(i32(ctx.voice[16]) >> 5u));
    CC = R1 == 0u;
    ctx.voice[20] = R3;
    R2 = 4u;
    if (CC) R2 = 3u;
    ctx.voice[21] = ((u32(i32(R0) >> R2)) - (u32(i32(ctx.voice[17]) >> 5u)));
    R2 = u32(i32(ctx.voice[26]) >> 5u);
    CC = P0 == 1u;
    R0 = 32767u;
    if (!CC) R0 = 0u;
    R0 = R0 - R2;
    R7 = R5 - R7;
    CC = i32(R0) <= i32(0u);
    ctx.voice[19] = R7;
    if (CC) goto step30;
    R0 = u32(i32(R0) >> 3u);
    R0 = R0 + 1u;
step14:
    ctx.voice[29] = R0;
    R2 = u32(i32(ctx.voice[27]) >> 5u);
    CC = P0 == 2u;
    R0 = 32767u;
    if (!CC) R0 = 0u;
    R0 = R0 - R2;
    CC = i32(R0) <= i32(0u);
    if (CC) goto step32;
    R0 = u32(i32(R0) >> 3u);
    R0 = R0 + 1u;
step15:
    ctx.voice[30] = R0;
    R0 = minimum(ctx.control[2], 32767u);
    R0 = maximum(R0, 0u);
    R0 = R0 * R4;
    R7 = ctx.voice[28];
    R7 = u32(i32(R7) >> 5u);
    R0 = u32(i32(R0) >> 15u);
    R0 = R0 - R7;
    CC = i32(R0) <= i32(0u);
    if (CC) goto step31;
    R0 = u32(i32(R0) >> 3u);
    R0 = R0 + 1u;
    R7 = R7 + R0;
step16:
    ctx.voice[31] = R0;
    R2 = ctx.control[7];
    CC = i32(R2) < i32(0u);
    if (CC) goto step27;
    CC = i32(R2) <= i32(32767u);
    if (CC) goto step22;
    R0 = 35691136u;
step17:
    R0 = R0 + ctx.voice[2];
    R2 = R0 >> 23u;
    ctx.voice[2] = R0;
    P4 = R2;
    R3 = R0 >> 8u;
    P0 = P4 << 1u;
    R6 = signed16(bank[((234468u + P0)) >> 1]);
    R2 = signed16(bank[((234470u + P0)) >> 1]);
    R2 = R2 - R6;
    R2 = R2 * (R3 & 32767u);
    CC = R1 == 0u;
    R2 = u32(i32(R2) >> 15u);
    R2 = R2 + R6;
    if (CC) goto step18;
    R0 = R0 << 1u;
    P3 = (R0 >> 23u);
    R0 = R0 >> 8u;
    R0 = R0 & 32767u;
    P0 = P3 << 1u;
    P5 = 234468u + P0;
    P4 = 234470u + P0;
    R3 = signed16(bank[(P5) >> 1]);
    R0 = R0 * ((signed16(bank[(P4) >> 1])) - R3);
    R1 = R2 << 3u;
    R0 = u32(i32(R0) >> 15u);
    R0 = R0 + R3;
    R2 = R1 - R2;
    R2 = R0 + R2;
    R2 = u32(i32(R2) >> 3u);
step18:
    R0 = ctx.control[3];
    CC = i32(R0) < i32(0u);
    if (CC) goto step35;
    CC = i32(R0) <= i32(32767u);
    if (!CC) goto step42;
    CC = i32(R0) <= i32(16384u);
    R1 = u32(i32(R0) >> 2u);
    if (CC) goto step46;
    R3 = R0 + u32(-16384);
    R3 = u32(i32(R3) >> 3u);
    R3 = R3 + R1;
    R1 = 32768u - R3;
    goto step43;
step19:
    R4 = 32767u;
    goto step12;
step20:
    R7 = (u32(i32(R3) >> 14u)) + 28600u;
    goto step11;
step21:
    R6 = R6 + u32(-53);
    R6 = minimum(R6, 40u);
    R6 = maximum(R6, 0u);
    R6 = R6 + (R7 + 33u);
    goto step2;
step22:
    P0 = (u32(i32((R2 * R2)) >> 15u));
    CC = i32(R2) <= i32(11795u);
    P0 = P0 + ((P0 + (P0 << 1)) << 2);
    if (CC) goto step45;
    CC = R2 == 11796u;
    P0 = P0 + 24348u;
    if (CC) goto step47;
    R2 = R2 + u32(-11796);
    R0 = (P0 + (((u32(i32(((R2 * R2) << 1u)) >> 15u))) << 2));
    R0 = R0 << 6u;
    goto step17;
step23:
    R3 = 1u;
    goto step8;
step24:
    R7 = 1u;
    goto step3;
step25:
    R0 = 1u;
    goto step6;
step26:
    R5 = R5 + 1u;
    ctx.voice[13] = R5;
    goto step1;
step27:
    R0 = 1086464u;
    goto step17;
step28:
    CC = R5 == 0u;
    if (CC) goto step10;
    R0 = R0 + ~(u32(i32(-R5) >> 3u));
    goto step10;
step29:
    I1 = 0u;
    R7 = 0u;
    goto step4;
step30:
    CC = R0 == 0u;
    if (CC) goto step14;
    R0 = -R0;
    R0 = u32(i32(R0) >> 3u);
    R0 = ~R0;
    goto step14;
step31:
    CC = R0 == 0u;
    if (CC) goto step16;
    R0 = -R0;
    R0 = u32(i32(R0) >> 3u);
    R0 = ~R0;
    R7 = R7 + R0;
    goto step16;
step32:
    CC = R0 == 0u;
    if (CC) goto step15;
    R0 = -R0;
    R0 = u32(i32(R0) >> 3u);
    R0 = ~R0;
    goto step15;
step33:
    I2 = 0u;
    R0 = 0u;
    goto step7;
step34:
    I0 = 0u;
    R4 = 0u;
    R3 = 0u;
    goto step9;
step35:
    R1 = 32768u;
    R2 = 0u;
    R3 = 32768u;
step36:
    P0 = ctx.control[0];
    P1 = ctx.control[1];
    R7 = R7 * 9175u;
    R0 = (P0 + P1);
    R0 = R0 + 0xffff6000u;
    R7 = u32(i32(R7) >> 15u);
    CC = i32(R0) <= i32(0u);
    R6 = 32768u - R7;
    if (CC) goto step37;
    R0 = R0 * 21847u;
    R0 = u32(i32(R0) >> 15u);
    CC = i32(R0) < i32(R7);
    if (CC) goto step37;
    R6 = 32768u - R0;
step37:
    R0 = u32(i32((R3 * R6)) >> 15u);
    CC = scratch[14] == 0u;
    if (CC) goto step40;
    R1 = R1 - R2;
    R1 = R1 * R6;
    R1 = u32(i32(R1) >> 15u);
step38:
    CC = ctx.voice[5] == 1u;
    if (CC) goto step41;
    R3 = ctx.voice[22];
    R2 = ctx.voice[23];
step39:
    R3 = u32(i32(R3) >> 5u);
    R2 = u32(i32(R2) >> 5u);
    R0 = R0 - R3;
    R1 = R1 - R2;
    ctx.voice[24] = R0;
    ctx.voice[25] = R1;
    return;
step40:
    R1 = R0;
    goto step38;
step41:
    R3 = R0 << 5u;
    R2 = R1 << 5u;
    ctx.voice[22] = R3;
    ctx.voice[23] = R2;
    ctx.voice[5] = 2u;
    goto step39;
step42:
    R1 = 22530u;
    R3 = 10238u;
step43:
    R2 = R2 * R3;
    R2 = u32(i32(R2) >> 15u);
    R3 = R2 + R1;
    goto step36;
step44:
    R2 = 16384u;
    R0 = 0u;
    R3 = 0u;
    R5 = 0u;
    R4 = 0u;
    goto step13;
step45:
    P5 = 11796u - R2;
    R0 = 24348u - (u32(i32(((P5 + (P5 << 2)))) >> 3u));
    R0 = R0 + P0;
    R0 = R0 << 6u;
    goto step17;
step46:
    R2 = R2 * R1;
    R2 = u32(i32(R2) >> 15u);
    R1 = 32768u - R1;
    R3 = R2 + R1;
    goto step36;
step47:
    R0 = P0;
    R0 = R0 << 6u;
    goto step17;
}
}
