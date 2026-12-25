/* car_sample_ground - Finds the ground under each wheel or corner of the car: its height, slope and surface, with bumps and wheel wobble added. Also counts how long the car has been off the edge of the ground. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 x, y, z; } V;
typedef struct { s32 a, b; } P;
typedef struct {
    u8 p0[0x244]; V pt[8]; u8 p1[0x460 - 0x2A4]; V x460[8]; u8 p2[0x520 - 0x4C0]; V x520[8]; u8 p3[0x6B8 - 0x580]; P f[4];
    u8 p4[0x890 - 0x6D8]; s32 x890[8]; s32 x8B0[8]; u8 p5[0x8EC - 0x8D0]; s32 x8EC[4]; u8 p6[0x920 - 0x8FC]; s32 x920[4];
    u8 p7[0xA24 - 0x930]; s32 xA24, xA28; u8 p8[0xA3A - 0xA2C]; s16 xA3A[8], xA4A[12], xA62[8]; u8 p9[0xABA - 0xA72]; s8 id;
    u8 pA[0xB08 - 0xABB]; u8 xB08[8]; u8 pB[0xB17 - 0xB10]; u8 xB17;
} Car;
typedef struct { u8 p0[0x240]; s32 x240[10]; } Set;
s32 math_mul_fixed(s32, s32);
s32 trk_get_ground_at_point(V *, V *, s16 *, s16 *, s16 *, s32);
Set *car_get_damage_record(s32);

void car_sample_ground(Car *c, s32 n) {
    s16 cnt = 0;
    s16 i;
    Set *s = car_get_damage_record(c->id);
    s32 t;

    for (i = 0; i < n; i++) {
        c->x890[i] = trk_get_ground_at_point(&c->pt[i], &c->x460[i], &c->xA3A[i], &c->xA4A[i], &c->xA62[i], c->x890[i]);
        if (c->xA3A[i] == -1) cnt++;
        if (i < 4) {
            t = s->x240[i + 6] + c->x920[i];
            if (t > 0x10000) t = 0x10000;
            c->x890[i] += math_mul_fixed(t, c->x8EC[i]);
        }
        if (c->xB08[i] != 0) {
            c->x890[i] += c->x8B0[i];
            c->x460[i] = c->x520[i];
            c->xA4A[i] = 0x2F;
        }
        if (c->xA4A[i] == 15 && c->xA24 == 0 && c->xB17 == 0) c->xA24 = 0x190000;
        if (i < 4) c->x890[i] -= c->f[i].b;
    }
    for (i = n; i < 8; i++) c->x890[i] = c->x890[i - 4] - 0x50000;
    if (cnt == n) c->xA28 += 0x10000;
    else c->xA28 = 0;
}
