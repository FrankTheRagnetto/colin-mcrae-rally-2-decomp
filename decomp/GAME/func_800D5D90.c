/* gfx_darken_car_in_shade - Darkens a car when the ground under its wheels is in shade, fading gradually, and gives it full brightness on open ground. (a best reading, not sure) */
typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 p0[0x6D8]; void *a; void *b; u8 p1[0xA3A - 0x6E0]; s16 w0, w1, w2, w3; u8 p2[0xAE3 - 0xA42]; u8 lum; } Car;
extern Car *D_800DE5D0[];
s32 math_mul_fixed(s32, s32);
void gfx_set_object_brightness(void *, s32);
s32 trk_get_ground_shade(s16);

void gfx_darken_car_in_shade(s32 arg0) {
    Car *c = D_800DE5D0[arg0];
    s32 v, a;

    v = trk_get_ground_shade(c->w0);
    v += trk_get_ground_shade(c->w1);
    v += trk_get_ground_shade(c->w2);
    v += trk_get_ground_shade(c->w3);
    v /= 4;
    if (v > 0x6666) {
        v = 0x10000 - math_mul_fixed(v - 0x6666, 0x1AAAA);
        if (v < 0) {
            v = 0;
        } else if (v > 0x10000) {
            v = 0x10000;
        }
        a = v << 8;
        a -= v;
        a = (u32)a >> 16;
        a &= 0xFF;
        a += c->lum;
        a >>= 1;
        c->lum = a;
        gfx_set_object_brightness(c->a, a);
        gfx_set_object_brightness(c->b, a);
    } else {
        gfx_set_object_brightness(c->a, 0xFF);
        gfx_set_object_brightness(c->b, 0xFF);
    }
}
