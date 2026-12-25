// Bark 32 by midnight94. Modified for OP-XY SDK 2. See LICENSE and UPSTREAM.md.
#pragma once
namespace bark::tone {
inline void strike_strings(Block& ctx, u32, u32) {
    bool CC = false;
    u32 P1 = 0, P3 = 0, P5 = 0, R0 = 0, R1 = 0, R2 = 0, R3 = 0, R5 = 0, R6 = 0, R7 = 0, remaining = 0;
    R1 = ctx.voice[37];
    R0 = ctx.voice[38];
    P1 = 0u;
    remaining = 48u;
step1:
    ctx.voice[(P1) >> 2] = 0u;
    P1 += 4u;
    if (--remaining) goto step1;
    ctx.voice[44] = 1u;
    ctx.voice[42] = R1;
    ctx.voice[37] = R1;
    ctx.voice[43] = R0;
    ctx.voice[38] = R0;
    R5 = (u32(i32(ctx.control[4]) >> 14u)) & 1u;
    R7 = 127u;
    ctx.voice[28] = R5;
    R6 = ctx.block[7];
    R0 = 15594515u;
    R3 = 0u;
    R2 = 127u;
step2:
    CC = R6 < R0;
    R2 = u32(i32(R2) >> 1u);
    if (!CC) goto step13;
    CC = i32(R2) <= i32(R3);
    if (CC) goto step5;
    R7 = R2 + R3;
    R7 = u32(i32(R7) >> 1u);
    CC = R6 < (bankWord((233416u + (R7 << 2))));
    if (CC) goto step4;
    goto step12;
step3:
    R2 = R3 + R7;
    R2 = u32(i32(R2) >> 1u);
    CC = R6 < (bankWord((233416u + (R2 << 2))));
    if (!CC) goto step13;
    R7 = R2;
step4:
    CC = i32(R3) < i32(R7);
    if (CC) goto step3;
step5:
    R0 = get8(ctx.block, 35u);
    CC = R0 == 0u;
    ctx.voice[27] = R3;
    if (CC) goto step15;
    R0 = minimum(R0, 127u);
    R7 = u32(i32(((128u - R0) * R0)) >> 7u);
step6:
    R1 = (maximum((minimum(ctx.control[6], 32767u)), 0u)) + u32(-16549);
    R1 = R1 * R7;
    R1 = R1 << 1u;
    R1 = u32(i32(R1) >> 15u);
    R1 = R1 + R0;
    R1 = minimum(R1, 127u);
    R1 = maximum(R1, 1u);
    CC = R5 == 0u;
    ctx.voice[29] = R1;
    if (!CC) goto step14;
    R0 = R1 << 4u;
    R0 = R0 + R1;
    R1 = u32(i32(R1) >> 1u);
    R1 = R1 + 16u;
    R0 = R0 + 2030u;
    ctx.voice[34] = R1;
step7:
    ctx.voice[8] = ((minimum((u32(i32((ctx.control[9] * R0)) >> 15u)), 5859u)) << 12u);
    R7 = ctx.control[8];
    CC = R7 == 1u;
    R5 = ctx.control[9];
    if (CC) goto step16;
    CC = R7 == 2u;
    if (CC) goto step18;
    CC = R7 == 3u;
    R7 = 45056u;
    if (!CC) R7 = 32768u;
step8:
    ctx.voice[9] = ((minimum((u32(i32(((u32(i32((R7 * R0)) >> 15u)) * R5)) >> 15u)), 5859u)) << 12u);
    R7 = ctx.control[8];
    CC = R7 == 1u;
    R5 = ctx.control[9];
    if (CC) goto step17;
    CC = R7 == 2u;
    if (CC) goto step23;
    CC = R7 == 3u;
    R7 = 45056u;
    if (!CC) R7 = 32768u;
step9:
    ctx.voice[10] = ((minimum((u32(i32(((u32(i32((R7 * R0)) >> 15u)) * R5)) >> 15u)), 5859u)) << 12u);
    R2 = ctx.control[8];
    CC = R2 == 1u;
    R5 = ctx.control[9];
    if (CC) goto step22;
    CC = R2 == 2u;
    if (CC) goto step19;
    CC = R2 == 3u;
    R2 = 45056u;
    if (!CC) R2 = 32768u;
step10:
    ctx.voice[11] = ((minimum((u32(i32(((u32(i32((R2 * R0)) >> 15u)) * R5)) >> 15u)), 5859u)) << 12u);
    R0 = ctx.control[8];
    CC = R0 == 1u;
    if (CC) goto step20;
    CC = R0 == 2u;
    if (CC) goto step21;
    CC = R0 == 3u;
    R0 = 10348u;
    if (!CC) R0 = 4096u;
step11:
    R1 = R1 * R0;
    ctx.voice[32] = (R6 ^ 0x9b971f09u);
    ctx.voice[20] = 1048544u;
    ctx.voice[22] = 1048544u;
    R3 = R3 + u32(-88);
    R3 = R3 * 1510u;
    R1 = u32(i32(R1) >> 12u);
    R3 = minimum(R3, 32767u);
    ctx.voice[34] = R1;
    R1 = 32767u - (maximum(R3, 0u));
    ctx.voice[24] = ((u32(i32((R1 * (maximum((minimum(ctx.control[2], 32767u)), 0u)))) >> 15u)) << 5u);
    return;
step12:
    R0 = R2;
    R2 = R7;
    R7 = R0;
step13:
    R3 = R2;
    R3 = R3 + 1u;
    CC = i32(R3) < i32(R7);
    if (!CC) goto step5;
    R2 = R3 + R7;
    R0 = bankWord((233416u + (((u32(i32(R2) >> 1u))) << 2)));
    goto step2;
step14:
    P3 = R1;
    R2 = R1;
    R2 = R2 * R1;
    P5 = 795u + ((P3 + ((P3 + (P3 << 2)) << 1)) << 1);
    R2 = u32(i32(R2) >> 4u);
    R0 = P5;
    R0 = R0 + R2;
    R2 = R3;
    R2 = R2 + u32(-41);
    R2 = R2 * 1540u;
    R1 = R1 + 14u;
    R2 = minimum(R2, 9600u);
    R1 = R1 << 1u;
    R2 = maximum(R2, 0u);
    ctx.voice[34] = R1;
    ctx.voice[47] = R2;
    goto step7;
step15:
    R7 = 0u;
    R0 = 1u;
    goto step6;
step16:
    R7 = 18022u;
    goto step8;
step17:
    R7 = 18022u;
    goto step9;
step18:
    R7 = 40960u;
    goto step8;
step19:
    R2 = 40960u;
    goto step10;
step20:
    R0 = 1466u;
    goto step11;
step21:
    R0 = 6769u;
    goto step11;
step22:
    R2 = 18022u;
    goto step10;
step23:
    R7 = 40960u;
    goto step9;
}
}
