/* gfx_copy_sun_pixels - If the sun is inside the picture, has the drawing hardware copy the spot at the sun's position aside, so the game can later check whether something covers it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s16 x, y; } P;
typedef struct { u8 p[0x207C]; } C;
typedef struct { u8 p[0x5A]; u16 b; u8 q[0x207C - 0x5C]; } E;
typedef struct { s16 u0; u16 cur; s16 w, h; E e[1]; } G;
typedef struct { u8 p[0x78]; s32 t[2]; } F;
extern G *D_80049A00;
extern F D_80056BB0;
extern P D_800D6AD0;
extern P D_800D6AD8;
extern s32 D_800D6AE8;
extern s32 D_800D6AEC;
s32 gfx_alloc_packet(s32);
void func_80047618(s32, P *, s16, s16);
void gfx_queue_in_layer(s32, s32);

void gfx_copy_sun_pixels(s32 arg0, s32 arg1) {
    s32 r;

    D_800D6AE8 = arg0;
    D_800D6AEC = arg1;
    D_800D6AD0.x = arg0 + D_80049A00->w / 2;
    D_800D6AD0.y = arg1 + D_80049A00->h / 2;
    if (D_800D6AD0.x >= 0 && D_800D6AD0.x < D_80049A00->w && D_800D6AD0.y >= 0 && D_800D6AD0.y < D_80049A00->h) {
        r = gfx_alloc_packet(0x18);
        D_800D6AD0.y += D_80049A00->e[D_80049A00->cur].b;
        func_80047618(r, &D_800D6AD0, D_800D6AD8.x, D_800D6AD8.y);
        gfx_queue_in_layer(D_80056BB0.t[D_80049A00->cur] + 0x100, r);
    }
}
