/* car_add_zone_damage - Adds a knock to the damage of the areas of the car near the hit; the car is divided into nine areas, three along its length by three across. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
typedef struct { u8 a[0x1D8]; s32 w, h, l; u8 b[0x598 - 0x1E4]; s32 x, y, z; u8 c[0xABA - 0x5A4]; s8 idx; } Car;
typedef struct { u8 a[0x21C]; s32 dmg[9]; u8 b[0x484 - 0x240]; } R;
extern R *D_800D6F60;
s32 math_mul_fixed(s32, s32);
#define FAR(a, b, r) ((a) - (b) >= 0 ? (r) < (a) - (b) : (r) < (b) - (a))

void car_add_zone_damage(Car *arg0, s32 arg1) {
    R *r = &D_800D6F60[arg0->idx];
    s32 m = math_mul_fixed(arg1, 0x8000);
    s32 dx, dz, rx, rz, rm, i, j, k, x, z, lim;

    arg1 = math_mul_fixed(arg1, 0x3333);
    dx = math_mul_fixed(arg0->w, 0xAAC0);
    dz = math_mul_fixed(arg0->l, 0xC000);
    rx = math_mul_fixed(arg0->w, 0x553F) + m;
    rz = math_mul_fixed(arg0->l, 0x4000) + m;
    rm = math_mul_fixed(arg0->l, 0x8000) + m;

    k = 0;
    z = -dz;
    for (i = 0; i < 3; i++) {
        lim = rz;
        if (i == 1)
            lim = rm;
        x = dx;
        for (j = 0; j < 3; j++) {
            if (!(FAR(arg0->x, x, rx) || FAR(arg0->z, z, lim))) {
                r->dmg[k] += arg1;
                if (r->dmg[k] > 0x640000)
                    r->dmg[k] = 0x640000;
            }
            x -= dx;
            k++;
        }
        z += dz;
    }
}
