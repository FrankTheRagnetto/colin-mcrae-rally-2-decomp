/* trk_compute_stage_temperatures - Works out the temperature of four stages from the rally, the weather and the hour: coldest from nine at night to five in the morning, warmest between noon and four, lower in bad weather. */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u32 a, b; } Set;
typedef struct { u8 p0[0x540]; union { Set s1[16]; Set s2[4][4]; } s; u8 p1[0x659 - 0x5C0]; union { u8 o1[16]; u8 o2[4][4]; } o; } G;
extern G D_8004FE54;
extern s32 D_80090DE8[];
extern s32 D_80090E0C[];
extern s32 D_80090E30[];
extern s32 D_80090E54[];
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
u16 trk_get_stage_hour(u8, s32, u8);
u8 track_get_rally(void);

#define SET D_8004FE54.s.s1[j]
#define OUT D_8004FE54.o.o1[j]
static inline u32 conv(u32 x) { if (x >= 6) x -= 3; return x; }
void trk_compute_stage_temperatures(s32 arg0) {
    s32 i; s32 j;

    for (j = arg0 * 4, i = 0; i < 4; j++, i++) {
        u32 a, b; s32 k, hi, lo; s32 v;
        if (SET.a >= 6) a = SET.a - 3; else a = SET.a;
        if (SET.b >= 6) a += SET.b - 3; else a += SET.b;
        k = math_div_fixed(a << 16, 0xA0000);
        if (k < 0) k = 0;
        else if (k > 0x10000) k = 0x10000;
        k = 0x10000 - k;
        hi = D_80090DE8[track_get_rally()] + math_mul_fixed(D_80090E0C[track_get_rally()], k);
        lo = D_80090E30[track_get_rally()] + math_mul_fixed(D_80090E54[track_get_rally()], k);
        v = trk_get_stage_hour(track_get_rally(), j, 0);
        if (v <= 500 || v >= 2100) {
            OUT = lo >> 16;
        } else if (v >= 1200 && v <= 1600) {
            OUT = hi >> 16;
        } else if (v < 1200) {
            k = (v / 100) << 16; OUT = (lo + math_mul_fixed(hi - lo, math_div_fixed(k - 0x50000, 0x70000))) >> 16;
        } else {
            k = (v / 100) << 16; OUT = (hi + math_mul_fixed(lo - hi, math_div_fixed(k - 0x100000, 0x50000))) >> 16;
        }
    }
}
