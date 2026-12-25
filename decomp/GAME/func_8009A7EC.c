/* gfx_compute_firework_colour - Works out the colour of a firework's stars: big fireworks change from one colour to another halfway through, and all of them fade to black in their last moments. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { u8 pad0[0x2C0]; s32 x2C0, x2C4, x2C8, x2CC; u8 pad2D0[0xC9]; u8 x399; } Car;
s32 math_mul_fixed(s32, s32);
void math_scale_vector(V *, V *, s32);

void gfx_compute_firework_colour(Car *arg0, Col *arg1, Col *arg2, Col *arg3) {
    V v;
    s32 t;

    if (arg0->x2C0 > 0xA0000) {
        if (arg0->x399 == 0) {
            *arg1 = *arg2;
            return;
        }
        t = arg0->x2C0 - arg0->x2CC;
        if (t > 0x50000) {
            *arg1 = *arg2;
        } else if (t < -0x50000) {
            *arg1 = *arg3;
        } else {
            t = math_mul_fixed(t, 0x1999) + 0x8000;
            v.x = (arg2->r - arg3->r) << 16;
            v.y = (arg2->g - arg3->g) << 16;
            v.z = (arg2->b - arg3->b) << 16;
            math_scale_vector(&v, &v, t);
            v.x += arg3->r << 16;
            v.y += arg3->g << 16;
            v.z += arg3->b << 16;
            if (v.x > 0xFF0000) {
                v.x = 0xFF0000;
            }
            if (v.y > 0xFF0000) {
                v.y = 0xFF0000;
            }
            if (v.z > 0xFF0000) {
                v.z = 0xFF0000;
            }
            arg1->r = v.x >> 16;
            arg1->g = v.y >> 16;
            arg1->b = v.z >> 16;
            arg1->a = 1;
        }
    } else {
        t = math_mul_fixed(arg0->x2C0, 0x1999);
        if (t > 0x10000) {
            t = 0x10000;
        } else if (t < 0) {
            t = 0;
        }
        if (arg0->x399 != 0) {
            v.x = arg3->r << 16;
            v.y = arg3->g << 16;
            v.z = arg3->b << 16;
        } else {
            v.x = arg2->r << 16;
            v.y = arg2->g << 16;
            v.z = arg2->b << 16;
        }
        arg1->r = math_mul_fixed(v.x, t) >> 16;
        arg1->g = math_mul_fixed(v.y, t) >> 16;
        arg1->b = math_mul_fixed(v.z, t) >> 16;
        arg1->a = 1;
    }
}
