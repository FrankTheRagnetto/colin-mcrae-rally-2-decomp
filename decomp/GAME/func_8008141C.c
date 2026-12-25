/* car_resist_sudden_slopes - When a wheel, or a corner of a rolling car, runs into ground that suddenly tilts by more than 10 degrees, pushes back against the car, harder the sharper the change. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct {
    u8 pad0[0x3E8]; V a[10]; V b[8]; V c[8]; u8 pad520[0xE4]; V f[8]; u8 pad664[0xAC]; s32 x710; u8 pad714[0x3B8];
    s8 xACC[8]; s8 xAD4; u8 padAD5[0x2F]; u8 xB04[8]; u8 padB0C[0xD]; u8 xB19;
} Car;
extern Car *D_800DB1CC;
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
s16 math_arccosine(s32);
void math_scale_vector(V *, V *, s32);
void math_divide_vector(V *, V *, s32);
s32 math_dot_product(V *, V *);
s32 math_vector_length(V *);

#define AT(o, i) ((V *)((i) * 12 + (u32)D_800DB1CC + (o)))

void car_resist_sudden_slopes(s32 arg0) {
    s32 h[8];
    V v;
    u8 hit[8];
    s32 i, d, k, n;
    s32 cnt = 0;
    u8 ok;

    n = 4;
    if (D_800DB1CC->xB19) {
        n = 8;
        if (D_800DB1CC->xAD4 > 0) {
            arg0 = math_div_fixed(D_800DB1CC->x710, 0x80000);
        }
    }
    for (i = 0; i < n; i++) {
        hit[i] = 0;
        ok = 0;
        if (D_800DB1CC->xB19 == 0) {
            ok = D_800DB1CC->xB04[i] != 0;
        } else if (D_800DB1CC->xACC[i] == 0) {
            ok = 1;
        }
        if (ok) {
            d = math_dot_product(&D_800DB1CC->b[i], &D_800DB1CC->c[i]);
            if (d > 0xFFFF) {
                h[i] = 0;
            } else {
                h[i] = math_arccosine(d) * 0x1680;
            }
            if (h[i] > 0xA0000 && D_800DB1CC->b[i].y < D_800DB1CC->c[i].y) {
                math_scale_vector(&v, &D_800DB1CC->c[i], math_dot_product(&D_800DB1CC->a[i], &D_800DB1CC->c[i]));
                {
                    V *q = AT(0x3E8, i);
                    v.x = q->x - v.x;
                    v.y = q->y - v.y;
                    v.z = q->z - v.z;
                }
                if (math_dot_product(&v, &D_800DB1CC->b[i]) < 0) {
                    hit[i] = 1;
                    cnt++;
                }
            }
        }
    }
    if (cnt > 0) {
        k = math_div_fixed(0x140000, cnt << 16);
        for (i = 0; i < n; i++) {
            if (hit[i]) {
                math_scale_vector(&v, &D_800DB1CC->c[i], math_dot_product(&D_800DB1CC->b[i], &D_800DB1CC->c[i]));
                {
                    V *q = AT(0x460, i);
                    v.x = q->x - v.x;
                    v.y = q->y - v.y;
                    v.z = q->z - v.z;
                }
                math_divide_vector(&v, &v, math_vector_length(&v));
                d = math_dot_product(&v, &D_800DB1CC->a[i]);
                if ((d < 0 ? -d : d) > 0x10000) {
                    if (d < 0) {
                        v.x = -v.x;
                        v.y = -v.y;
                        v.z = -v.z;
                    }
                } else {
                    math_scale_vector(&v, &v, d);
                }
                h[i] -= 0xA0000;
                d = math_mul_fixed(h[i], 0x51E);
                if (d > 0x10000) {
                    d = 0x10000;
                }
                math_scale_vector(&v, &v, -math_mul_fixed(d, math_mul_fixed(arg0, k)));
                {
                    V *q = AT(0x604, i);
                    q->x += v.x;
                    q->y += v.y;
                    q->z += v.z;
                }
            }
        }
    }
}
