/* gfx_get_wind_push - Works out how hard and which way the wind pushes right now: the current gust times how heavy the rain or snow is, doubled in one of the two kinds of falling weather. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s32 state; u8 p[0x50]; s32 v; u8 q[0x24]; } A;
typedef struct { s32 x, y, z, w, s; } B;
extern B D_800E3CB0;
extern A *D_800E422C;
extern u8 D_800E4258;
s32 math_div_fixed(s32, s32);
s32 math_mul_fixed(s32, s32);
void gfx_get_wind_push(s32 *arg0) {
    s32 sum = 0;
    u8 flag = 0;
    s32 v;
    s32 i;
    if (D_800E4258 == 1) {
        v = D_800E422C->v;
        flag = D_800E422C->state == 2;
    } else {
        for (i = 0; i < D_800E4258; i++) {
            sum += D_800E422C[i].v;
            if (D_800E422C[i].state == 2) flag = 1;
        }
        if (D_800E4258 != 0) v = math_div_fixed(sum, D_800E4258 << 16);
        else v = 0;
    }
    if (v < 0x4CCC) v = 0x4CCC;
    if (flag) {
        arg0[0] = math_mul_fixed(D_800E3CB0.x, math_mul_fixed(0x20000, math_mul_fixed(v, D_800E3CB0.s)));
        arg0[1] = math_mul_fixed(D_800E3CB0.y, math_mul_fixed(0x20000, math_mul_fixed(v, D_800E3CB0.s)));
        arg0[2] = math_mul_fixed(D_800E3CB0.z, math_mul_fixed(0x20000, math_mul_fixed(v, D_800E3CB0.s)));
    } else {
        arg0[0] = math_mul_fixed(D_800E3CB0.x, math_mul_fixed(v, D_800E3CB0.s));
        arg0[1] = math_mul_fixed(D_800E3CB0.y, math_mul_fixed(v, D_800E3CB0.s));
        arg0[2] = math_mul_fixed(D_800E3CB0.z, math_mul_fixed(v, D_800E3CB0.s));
    }
}
