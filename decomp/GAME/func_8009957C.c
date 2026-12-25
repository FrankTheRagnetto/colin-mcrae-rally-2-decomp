/* car_flicker_damaged_headlights - Makes the headlights flicker once the front of the car is badly damaged: they drop to half brightness for short random moments, more often the worse the damage. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
typedef struct { u8 a[0x29C]; s32 v; u8 b[0x40C - 0x2A0]; s32 t; u8 c[0x482 - 0x410]; u8 flip; } R;
typedef struct { u8 a[0xABA]; s8 idx; } Car;
extern R *D_800DB634[];
s32 rand(void);
s32 math_mul_fixed(s32, s32);

void car_flicker_damaged_headlights(Car *c) {
    R *r = D_800DB634[c->idx];
    s32 v, w, u;

    if (r->v > 0x8000) {
        v = math_mul_fixed(r->v - 0x8000, 0x20000);
        if (v < 0)
            v = 0;
        else if (v > 0x10000)
            v = 0x10000;
        v = math_mul_fixed(v, 0xCCCC);
        if (r->t <= 0) {
            if (r->flip) {
                r->flip = 0;
                w = math_mul_fixed((rand() & 0x7FFF) * 2, 0xFA0000);
                u = 0x10000 - v;
                r->t = math_mul_fixed(u, w);
                r->t += math_mul_fixed(u, 0x320000);
            } else {
                r->flip = 1;
                w = math_mul_fixed((rand() & 0x7FFF) * 2, 0xF0000);
                r->t = math_mul_fixed(v, w);
                r->t += math_mul_fixed(v, 0);
            }
        } else {
            r->t -= 0x10000;
        }
    }
}
