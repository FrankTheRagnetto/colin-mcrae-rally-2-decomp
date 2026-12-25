/* car_scrape_body - When the car is not standing on its wheels, slows every corner of the body that is touching the ground, as if it were scraping along on its side or roof. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V;
typedef struct {
    u8 p0[0x3E8];
    V a[8];
    V c;
    u8 p1[0x604 - 0x454];
    V b[8];
    u8 p2[0x864 - 0x664];
    s32 k;
    u8 p3[0x9B4 - 0x868];
    s32 hi[8];
    s32 lim[8];
    u8 p4[0xACC - 0x9F4];
    s8 off[8];
    u8 p5[0xAF6 - 0xAD4];
    u8 stop;
} G;
extern G *D_800DB1CC;
extern V D_800DB1F8;
s32 math_dot_product(V *, V *);
void math_scale_vector(V *, V *, s32);
s32 math_vector_length(V *);
void math_divide_vector(V *, V *, s32);
s32 math_mul_fixed(s32, s32);

#define abs(x) __builtin_abs(x)
void car_scrape_body(void) {
    V d;
    V n;
    s32 i, len, f;
    V *p;

    if (D_800DB1CC->stop == 0) {
        for (i = 7; i >= 0; i--) {
            if (D_800DB1CC->off[i] == 0) {
                math_scale_vector(&d, &D_800DB1CC->c, math_dot_product(&D_800DB1CC->c, &D_800DB1CC->a[i]));
                p = (V *)(i * 12 + (u32)D_800DB1CC + 0x3E8);
                d.x = p->x - d.x;
                d.y = p->y - d.y;
                d.z = p->z - d.z;
                len = math_vector_length(&d);
                if (len > 0) {
                    do { math_divide_vector(&n, &d, len); } while (0);
                    do { f = -math_mul_fixed(len, D_800DB1CC->k); } while (0);
                    if (abs(len) <= 0xFFFF) {
                        f -= math_vector_length(&D_800DB1F8);
                    }
                    if (D_800DB1CC->lim[i] < abs(f)) {
if (f > 0) { f = D_800DB1CC->hi[i]; } else { f = -D_800DB1CC->hi[i]; }
                    }
                    math_scale_vector(&D_800DB1CC->b[i], &n, f);
                }
            }
        }
    }
}
