// Bark 32 by midnight94. Modified for OP-XY SDK 2. See LICENSE and UPSTREAM.md.
#pragma once
namespace bark::tone {
inline void tine_envelopes(Block& ctx, u32, u32, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    bool CC = false;
    u32 FP = 0, I0 = 0, I1 = 0, I2 = 0, I3 = 0, P0 = 0, P1 = 0, P3 = 0, P4 = 0, P5 = 0, R0 = 0, R1 = 0, R2 = 0, R3 = 0, R4 = 0, R5 = 0, R6 = 0, R7 = 0;
    u32 scratch[32]{};
    R2 = arg2;
    scratch[11] = arg3;
    scratch[12] = arg4;
    scratch[13] = arg5;
    scratch[14] = arg6;
    R0 = ctx.control[0];
    P0 = ctx.control[5];
    R0 = minimum(R0, 32767u);
    R7 = scratch[13];
    R0 = maximum(R0, 0u);
    R0 = R0 + u32(-15887);
    R1 = ctx.control[1];
    R1 = minimum(R1, 32767u);
    R1 = maximum(R1, 0u);
    CC = i32(P0) < i32(0u);
    R1 = R1 + u32(-16549);
    if (!CC) goto step1;
    goto step38;
step1:
    CC = i32(P0) <= i32(32767u);
    if (CC) goto step28;
    P0 = 5235u;
step2:
    P4 = R0;
    R3 = u32(i32(R1) >> 1u);
    R4 = 16384u - R3;
    R6 = u32(i32(R0) >> 3u);
    R6 = R4 - R6;
    P5 = P4 + (P4 << 1);
    R3 = R3 + 16384u;
    P3 = R6;
    P4 = P4 + (P5 << 2);
    R6 = u32(i32(R0) >> 2u);
    R6 = R3 + R6;
    R3 = P4;
    R3 = u32(i32(R3) >> 4u);
    I0 = R6;
    R3 = R3 + 16384u;
    R3 = R3 - (u32(i32(R1) >> 2u));
    R6 = R0 << 4u;
    R6 = R6 - R0;
    R6 = u32(i32(R6) >> 4u);
    R0 = ctx.voice[6];
    R6 = R6 + 16384u;
    R1 = u32(i32(R1) >> 3u);
    CC = R0 == 0u;
    R6 = R6 + R1;
    if (CC) goto step3;
    CC = i32(R0) <= i32(23u);
    if (!CC) goto step3;
    R0 = R0 + 1u;
    ctx.voice[6] = R0;
step3:
    R4 = ctx.voice[4];
    R1 = (u32(i32(R4) >> 2u)) + 89u;
    R1 = R1 * R0;
    R1 = R1 * ctx.control[10];
    R0 = ctx.voice[44];
    I1 = R1;
    CC = R0 == 0u;
    P5 = (u32(i32(R1) >> 15u));
    R4 = R4 << 3u;
    if (!CC) goto step36;
    P4 = R4 + 261096u;
step4:
    R0 = ctx.voice[47];
    CC = R0 == 0u;
    R4 = R2 << 2u;
    if (CC) goto step35;
    R5 = u32(-10500) * R0;
    R0 = R0 + u32(-1);
    R5 = R5 + 32768u;
    ctx.voice[47] = R0;
step5:
    FP = ctx.voice[10];
    R0 = signed16(bank[(P4) >> 1]);
    CC = i32(FP) <= i32(0u);
    if (CC) goto step37;
    R1 = P0;
    R0 = signed16(R0);
    R0 = R0 * R1;
    R1 = P5;
    R0 = u32(i32(R0) >> 14u);
    R0 = R0 + R1;
    R0 = R0 * (u32(i32(FP) >> 8u));
    R0 = u32(i32(R0) >> 8u);
    CC = R0 == 0u;
    if (!CC) goto step6;
    R0 = 1u;
step6:
    R0 = FP - R0;
    FP = (u32(i32(R0) >> 19u));
    I3 = ((R0 << 13u) >> 21u);
step7:
    ctx.voice[10] = R0;
    CC = R2 <= 832718079u;
    if (!CC) goto step34;
    R0 = 832718080u - R2;
    R0 = R0 >> 13u;
    CC = R0 <= 32767u;
    if (CC) goto step8;
    goto step57;
step8:
    R0 = R0 * R5;
step9:
    R1 = P3;
    R0 = u32(i32(R0) >> 15u);
    R0 = R0 * R1;
    R1 = I3;
    R0 = u32(i32(R0) >> 15u);
    I2 = R0;
    R0 = R0 * R1;
    R0 = R0 + 1024u;
    R0 = u32(i32(R0) >> 11u);
    R1 = FP;
    R1 = (R0 + ((I2 * R1)));
    R1 = R1 << 5u;
step10:
    FP = R2;
    ctx.voice[18] = (u32(i32((R1 - ctx.voice[14])) >> 5u));
    P3 = FP << 1u;
    FP = ctx.voice[11];
    R0 = signed16(bank[(P4 + 2u) >> 1]);
    CC = i32(FP) <= i32(0u);
    if (CC) goto step39;
    R1 = P0;
    R0 = signed16(R0);
    R0 = R0 * R1;
    R1 = P5;
    R0 = u32(i32(R0) >> 14u);
    R0 = R0 + R1;
    R0 = R0 + (u32(i32(I1) >> 18u));
    R0 = R0 * (u32(i32(FP) >> 8u));
    R0 = u32(i32(R0) >> 8u);
    CC = R0 == 0u;
    if (!CC) goto step11;
    R0 = 1u;
step11:
    R0 = FP - R0;
    I1 = (u32(i32(R0) >> 19u));
    I2 = ((R0 << 13u) >> 21u);
step12:
    CC = P3 <= 832718079u;
    ctx.voice[11] = R0;
    if (!CC) goto step33;
    R1 = (832718080u - P3);
    R1 = R1 >> 13u;
    CC = R1 <= 32767u;
    if (CC) goto step13;
    goto step60;
step13:
    R0 = R1;
    R0 = R0 * R5;
step14:
    R1 = I0;
    R0 = u32(i32(R0) >> 15u);
    R0 = R0 * R1;
    R1 = I2;
    R0 = u32(i32(R0) >> 15u);
    FP = R0;
    I0 = (u32(i32(((R0 * R1) + 1024u)) >> 11u));
    R1 = I1;
    R1 = (I0 + ((FP * R1)));
    R1 = R1 << 5u;
step15:
    FP = R2;
    ctx.voice[19] = (u32(i32((R1 - ctx.voice[15])) >> 5u));
    P3 = FP + P3;
    FP = ctx.voice[12];
    R0 = signed16(bank[(P4 + 4u) >> 1]);
    CC = i32(FP) <= i32(0u);
    if (CC) goto step54;
    R1 = P0;
    R0 = signed16(R0);
    R0 = R0 * R1;
    R1 = P5;
    R0 = u32(i32(R0) >> 14u);
    R0 = R0 + R1;
    R0 = R0 + (u32(i32(R1) >> 2u));
    R0 = R0 * (u32(i32(FP) >> 8u));
    R0 = u32(i32(R0) >> 8u);
    CC = R0 == 0u;
    if (!CC) goto step16;
    R0 = 1u;
step16:
    R0 = FP - R0;
    I0 = (u32(i32(R0) >> 19u));
    R1 = R0 << 13u;
    R1 = R1 >> 21u;
step17:
    CC = P3 <= 832718079u;
    ctx.voice[12] = R0;
    if (!CC) goto step29;
    R0 = (832718080u - P3);
    R0 = R0 >> 13u;
    CC = R0 <= 32767u;
    if (!CC) goto step58;
    R0 = R0 * R5;
step18:
    R0 = u32(i32(R0) >> 15u);
    R0 = R0 * R3;
    R0 = u32(i32(R0) >> 15u);
    R1 = R1 * R0;
    R1 = R1 + 1024u;
    R0 = R0 * I0;
    R0 = (u32(i32(R1) >> 11u)) + R0;
    R0 = R0 << 5u;
step19:
    ctx.voice[20] = (u32(i32((R0 - ctx.voice[16])) >> 5u));
    R0 = signed16(bank[(P4 + 6u) >> 1]);
    P4 = ctx.voice[13];
    CC = i32(P4) <= i32(0u);
    if (CC) goto step40;
    R1 = P0;
    R0 = signed16(R0);
    R0 = R0 * R1;
    R3 = P5;
    P5 = P5 + (P5 << 1);
    R0 = u32(i32(R0) >> 14u);
    R1 = P5;
    R1 = u32(i32(R1) >> 3u);
    R0 = R0 + R3;
    R0 = R0 + R1;
    R0 = R0 * (u32(i32(P4) >> 8u));
    R0 = u32(i32(R0) >> 8u);
    CC = R0 == 0u;
    if (!CC) goto step20;
    R0 = 1u;
step20:
    R3 = P4 - R0;
    R1 = R3 << 13u;
    R0 = u32(i32(R3) >> 19u);
    R1 = R1 >> 21u;
step21:
    ctx.voice[13] = R3;
    CC = R4 <= 832718079u;
    if (!CC) goto step32;
    R4 = 832718080u - R4;
    R4 = R4 >> 13u;
    CC = R4 <= 32767u;
    if (!CC) goto step59;
    R6 = R6 * (u32(i32((R4 * R5)) >> 15u));
    R6 = u32(i32(R6) >> 15u);
    R1 = R1 * R6;
    R0 = R0 * R6;
    R0 = (u32(i32((R1 + 1024u)) >> 11u)) + R0;
    R0 = R0 << 5u;
step22:
    R0 = R0 - ctx.voice[17];
    R0 = u32(i32(R0) >> 5u);
    CC = R7 == 0u;
    ctx.voice[21] = R0;
    R1 = 32767u;
    R0 = ctx.voice[24];
    if (CC) R1 = 0u;
    R0 = u32(i32(R0) >> 5u);
    R1 = R1 - R0;
    CC = i32(R1) <= i32(0u);
    if (CC) goto step53;
    R3 = R0;
    R1 = u32(i32(R1) >> 3u);
    R3 = R3 + 1u;
    R3 = R1 + R3;
    R1 = R3 - R0;
step23:
    CC = R7 == 2u;
    R6 = u32(i32(ctx.voice[22]) >> 5u);
    R0 = 32767u;
    if (!CC) R0 = 0u;
    R0 = R0 - R6;
    CC = i32(R0) <= i32(0u);
    if (CC) goto step52;
    R0 = u32(i32(R0) >> 3u);
    R0 = R0 + 1u;
step24:
    ctx.voice[43] = R1;
    ctx.voice[42] = R0;
    R0 = ctx.control[2];
    R0 = minimum(R0, 32767u);
    R7 = ctx.voice[23];
    R0 = maximum(R0, 0u);
    R0 = R0 - R7;
    CC = i32(R0) <= i32(0u);
    if (CC) goto step51;
    R0 = u32(i32(R0) >> 3u);
    R7 = R7 + 1u;
    R7 = R0 + R7;
step25:
    CC = R2 <= 99999999u;
    ctx.voice[23] = R7;
    if (CC) goto step31;
    R6 = 32767u - ((R2 + 0xfa0a1f00u) >> 12u);
    R6 = maximum(R6, 0u);
step26:
    R2 = (u32(i32(((32767u - R7) * R7)) >> 16u)) + R7;
    R0 = (u32(i32(R3) >> 2u)) + 23300u;
    R3 = u32(i32(R3) >> 7u);
    R0 = R0 * R2;
    R1 = R3 + 2310u;
    R1 = R1 * R2;
    R0 = u32(i32(R0) >> 15u);
    R1 = u32(i32(R1) >> 15u);
    R0 = R0 * R6;
    R2 = 3420u - R1;
    R1 = ctx.voice[7];
    CC = R1 == 0u;
    R0 = u32(i32(R0) >> 15u);
    if (CC) goto step30;
    R6 = ctx.voice[38];
    R3 = ctx.voice[39];
step27:
    R6 = u32(i32(R6) >> 5u);
    R3 = u32(i32(R3) >> 5u);
    R0 = R0 - R6;
    R2 = R2 - R3;
    ctx.voice[40] = R0;
    ctx.voice[41] = R2;
    R0 = ctx.control[7];
    CC = i32(R0) < i32(0u);
    if (CC) goto step41;
    CC = i32(R0) <= i32(32767u);
    if (!CC) goto step56;
    P0 = (u32(i32((R0 * R0)) >> 15u));
    CC = i32(R0) <= i32(11795u);
    P0 = P0 + ((P0 + (P0 << 1)) << 2);
    if (CC) goto step61;
    CC = R0 == 11796u;
    P0 = P0 + 24348u;
    if (CC) goto step64;
    R0 = R0 + u32(-11796);
    R0 = R0 * R0;
    R0 = (P0 + (((u32(i32((R0 << 1u)) >> 15u))) << 2));
    R0 = R0 << 6u;
    goto step42;
step28:
    CC = i32(P0) <= i32(16548u);
    if (!CC) goto step62;
    P5 = 16549u - P0;
    P0 = ((u32(i32(((P5 + (P5 << 2)))) >> 1u)) + 16384u);
    goto step2;
step29:
    R0 = 0u;
    goto step19;
step30:
    R6 = R0 << 5u;
    R3 = R2 << 5u;
    ctx.voice[38] = R6;
    ctx.voice[39] = R3;
    goto step27;
step31:
    R6 = 32767u;
    goto step26;
step32:
    R0 = 0u;
    goto step22;
step33:
    R1 = 0u;
    goto step15;
step34:
    R1 = 0u;
    goto step10;
step35:
    R5 = 32768u;
    goto step5;
step36:
    P4 = R4 + 271336u;
    goto step4;
step37:
    I3 = 0u;
    FP = 0u;
    R0 = 0u;
    goto step7;
step38:
    P0 = 57756u;
    goto step2;
step39:
    I2 = 0u;
    I1 = 0u;
    R0 = 0u;
    goto step12;
step40:
    R1 = 0u;
    R0 = 0u;
    R3 = 0u;
    goto step21;
step41:
    R0 = 1086464u;
step42:
    R0 = R0 + ctx.voice[1];
    ctx.voice[1] = R0;
    R2 = ctx.control[3];
    CC = i32(R2) < i32(0u);
    if (CC) goto step50;
    CC = i32(R2) <= i32(32767u);
    if (!CC) goto step55;
    CC = i32(R2) <= i32(16384u);
    R4 = u32(i32(R2) >> 2u);
    if (!CC) goto step63;
step43:
    R6 = 32768u - R4;
step44:
    P0 = (R0 >> 22u);
    R0 = R0 << 10u;
    R0 = R0 >> 17u;
    P4 = 272868u + (P0 << 1);
    R5 = signed16(bank[(P4) >> 1]);
    R0 = R0 * ((signed16(bank[(P4 + 2u) >> 1])) - R5);
    P0 = ctx.control[0];
    P1 = ctx.control[1];
    R0 = u32(i32(R0) >> 15u);
    R0 = R0 + R5;
    R0 = R0 * R4;
    R7 = R7 * 12452u;
    R3 = (P0 + P1);
    R3 = R3 + 0xffff6000u;
    R7 = u32(i32(R7) >> 15u);
    CC = i32(R3) <= i32(0u);
    R0 = u32(i32(R0) >> 15u);
    R5 = 32768u - R7;
    if (CC) goto step45;
    R3 = R3 * 21847u;
    R3 = u32(i32(R3) >> 15u);
    CC = i32(R3) < i32(R7);
    if (CC) goto step45;
    R5 = 32768u - R3;
step45:
    R6 = R0 + R6;
    R3 = R6;
    R7 = scratch[14];
    R3 = R3 * R5;
    CC = R7 == 0u;
    R3 = u32(i32(R3) >> 15u);
    if (CC) goto step48;
    R0 = R0 << 1u;
    R0 = R6 - R0;
    R0 = R0 * R5;
    R0 = u32(i32(R0) >> 15u);
step46:
    CC = R1 == 0u;
    if (CC) goto step49;
    R2 = ctx.voice[27];
    R1 = ctx.voice[28];
step47:
    R2 = u32(i32(R2) >> 5u);
    R1 = u32(i32(R1) >> 5u);
    R3 = R3 - R2;
    R0 = R0 - R1;
    ctx.voice[29] = R3;
    ctx.voice[30] = R0;
    return;
step48:
    R0 = R3;
    goto step46;
step49:
    R2 = R3 << 5u;
    R1 = R0 << 5u;
    ctx.voice[27] = R2;
    ctx.voice[28] = R1;
    ctx.voice[7] = 1u;
    goto step47;
step50:
    R4 = 0u;
    R6 = 32768u;
    goto step44;
step51:
    CC = R0 == 0u;
    if (CC) goto step25;
    R0 = -R0;
    R7 = R7 + u32(-1);
    R7 = R7 - (u32(i32(R0) >> 3u));
    goto step25;
step52:
    CC = R0 == 0u;
    if (CC) goto step24;
    R0 = -R0;
    R0 = u32(i32(R0) >> 3u);
    R0 = ~R0;
    goto step24;
step53:
    CC = R1 == 0u;
    R3 = R0;
    if (CC) goto step23;
    R1 = -R1;
    R1 = u32(i32(R1) >> 3u);
    R3 = R3 + u32(-1);
    R3 = R3 - R1;
    R1 = R3 - R0;
    goto step23;
step54:
    R1 = 0u;
    I0 = 0u;
    R0 = 0u;
    goto step17;
step55:
    R6 = 22530u;
    R4 = 10238u;
    goto step44;
step56:
    R0 = 35691136u;
    goto step42;
step57:
    R0 = R5 << 15u;
    R0 = R0 - R5;
    goto step9;
step58:
    R0 = R5 << 15u;
    R0 = R0 - R5;
    goto step18;
step59:
    R3 = R5 << 15u;
    R3 = R3 - R5;
    R3 = u32(i32(R3) >> 15u);
    R3 = R3 * R6;
    R3 = u32(i32(R3) >> 15u);
    R1 = R1 * R3;
    R0 = R0 * R3;
    R0 = (u32(i32((R1 + 1024u)) >> 11u)) + R0;
    R0 = R0 << 5u;
    goto step22;
step60:
    R0 = R5 << 15u;
    R0 = R0 - R5;
    goto step14;
step61:
    P5 = 11796u - R0;
    R0 = 24348u - (u32(i32(((P5 + (P5 << 2)))) >> 3u));
    R0 = R0 + P0;
    R0 = R0 << 6u;
    goto step42;
step62:
    P0 = P0 + u32(-16549);
    P0 = (16384u - (u32(i32(((P0 + ((P0 + (P0 << 2)) << 1)))) >> 4u)));
    goto step2;
step63:
    R4 = R4 + (u32(i32((R2 + u32(-16384))) >> 3u));
    goto step43;
step64:
    R0 = P0;
    R0 = R0 << 6u;
    goto step42;
}
}
