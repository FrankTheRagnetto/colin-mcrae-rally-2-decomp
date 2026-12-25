/* gfx_pick_random_sky_direction - Picks a random compass direction and stores it, when a random weather timer runs out; no code read so far uses the stored direction. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } Vec;
extern s16 D_80013140[];
extern Vec D_800D6A58;
s32 rand(void);
s32 math_mul_fixed(s32, s32);

s32 gfx_pick_random_sky_direction(void) {
    s16 a;

    a = (math_mul_fixed((rand() & 0x7FFF) * 2, 0x1670000) / 360) >> 4;
    D_800D6A58.x = D_80013140[a & 0xFFF] * 4;
    D_800D6A58.y = 0;
    D_800D6A58.z = D_80013140[(a + 0x400) & 0xFFF] * 4;
    return 0;
}
