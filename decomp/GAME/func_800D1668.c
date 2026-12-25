/* gfx_update_wind_gusts - Makes the wind rise and fall by itself: it holds a strength for a random time, then drifts to a new random one; when it snows the new gusts are half as strong and slower to come. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad0[0xC]; s32 unkC, unk10, unk14, unk18, unk1C; } S;
typedef struct { s32 unk0; u8 pad4[0x78]; } T;
extern s32 D_800D7288;
extern S D_800E3CB0;
extern T *D_800E422C;
extern u8 D_800E4258;
s32 math_mul_fixed(s32, s32);
s32 rand(void);

void gfx_update_wind_gusts(void) {
    s32 i;
    u8 found;

    if (D_800E3CB0.unk1C != 0) {
        D_800E3CB0.unk1C -= D_800D7288;
        if (D_800E3CB0.unk1C < 0) {
            D_800E3CB0.unk1C = 0;
        }
        return;
    }
    if (D_800E3CB0.unk10 != D_800E3CB0.unk14) {
        if (D_800E3CB0.unk10 > D_800E3CB0.unk14) {
            D_800E3CB0.unk10 -= math_mul_fixed(D_800E3CB0.unk18, D_800D7288);
            if (D_800E3CB0.unk10 < D_800E3CB0.unk14) {
                D_800E3CB0.unk10 = D_800E3CB0.unk14;
            }
        } else if (D_800E3CB0.unk10 < D_800E3CB0.unk14) {
            D_800E3CB0.unk10 += math_mul_fixed(D_800E3CB0.unk18, D_800D7288);
            if (D_800E3CB0.unk10 > D_800E3CB0.unk14) {
                D_800E3CB0.unk10 = D_800E3CB0.unk14;
            }
        }
    }
    if (D_800E3CB0.unk10 == D_800E3CB0.unk14) {
        D_800E3CB0.unk1C = math_mul_fixed(0x4B0000, (rand() & 0x7FFF) * 2) + 0x190000;
        D_800E3CB0.unk14 = math_mul_fixed(0x10000, (rand() & 0x7FFF) * 2);
        D_800E3CB0.unk18 = math_mul_fixed(0x667, (rand() & 0x7FFF) * 2) + 0x147;
        D_800E3CB0.unkC = D_800E3CB0.unk10;
        found = 0;
        for (i = 0; i < D_800E4258; i++) {
            if (D_800E422C[i].unk0 == 2) {
                found = 1;
                i = D_800E4258;
            }
        }
        if (found) {
            D_800E3CB0.unk14 = math_mul_fixed(D_800E3CB0.unk14, 0x8000);
            D_800E3CB0.unk18 = math_mul_fixed(D_800E3CB0.unk18, 0x8000);
        }
    }
}
