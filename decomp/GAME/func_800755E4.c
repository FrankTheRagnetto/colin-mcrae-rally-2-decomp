/* car_find_corners_past_wall - Finds which of the car's four corners have crossed a wall and how deep each one is. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
typedef struct {
    V3 q0;
    u8 p0[0x20];
    V3 a[4];
    V3 b[4];
} Side;
typedef struct { u8 p[0x29]; u8 on; } Flags;
extern void *D_800DA5BC;
extern u8 D_800DA5C4, D_800DA5C5, D_800DA5C6, D_800DA5C7, D_800DA5C8;
extern s32 D_800DA5CC[4];
extern u8 D_800DA5DC[4];
extern u8 D_800DA5E0[4];
extern V3 D_800DA60C;
extern V3 D_800DA61C;
extern V3 D_800DA62C;
extern u8 D_800DA638;
s32 math_mul_fixed(s32, s32);
s32 math_dot_product(V3 *, V3 *);
void math_divide_vector(V3 *, V3 *, s32);
s32 func_8003E284(s32);

#define COR(o, f) (V3 *)(i * 12 + (u32)D_800DA5BC + o)
#define SUB(d, a, b) d.x = a.x - b->x; d.y = a.y - b->y; d.z = a.z - b->z
void car_find_corners_past_wall(void) {
    V3 a, b, n, c, d;
    s32 i, s, t, u, m, len;
    u8 r;
    V3 *v;

    if (D_800DA638) {
        D_800DA638 = 0;
        d.x = D_800DA61C.z - D_800DA60C.z;
        d.y = 0;
        d.z = D_800DA60C.x - D_800DA61C.x;
        m = math_mul_fixed(d.x, d.x);
        len = func_8003E284(m + math_mul_fixed(d.z, d.z)) << 2;
        if (math_dot_product(&d, &D_800DA62C) <= 0) math_divide_vector(&d, &d, -len);
        else math_divide_vector(&d, &d, len);
        D_800DA62C = d;
    }
    D_800DA5C6 = 0;
    D_800DA5C5 = 0;
    D_800DA5C8 = 0;
    D_800DA5C7 = 0;
    n.x = -D_800DA62C.z;
    n.y = 0;
    n.z = D_800DA62C.x;
    for (i = 0; i < 4; i++) {
        v = COR(0x2C, a);
        SUB(a, D_800DA60C, v);
        SUB(b, D_800DA61C, v);
        s = math_dot_product(&a, &n);
        t = math_dot_product(&b, &n);
        D_800DA5CC[i] = math_dot_product(&a, &D_800DA62C);
        if (D_800DA5CC[i] >= 0) D_800DA5C7++;
        else D_800DA5C8++;
        if (s == 0 || t == 0 || (s > 0 && t < 0) || (s < 0 && t > 0)) {
            r = 1;
            if ((D_800DA5CC[i] >= 0 && D_800DA5C4 == 0) || (D_800DA5CC[i] < 0 && D_800DA5C4 != 0)) {
                if (((Flags *)D_800DA5BC)->on) {
                    V3 *w = COR(0x5C, b);
                    SUB(c, D_800DA60C, w);
                    u = math_dot_product(&c, &D_800DA62C);
                    if (D_800DA5CC[i] > 0) {
                        if (D_800DA5CC[i] < u) r = 0;
                    } else if (D_800DA5CC[i] < 0) {
                        if (u < D_800DA5CC[i]) r = 0;
                    }
                }
            }
            if (r) {
                if (D_800DA5CC[i] >= 0) {
                    D_800DA5DC[D_800DA5C5] = i;
                    D_800DA5C5++;
                } else {
                    D_800DA5E0[D_800DA5C6] = i;
                    D_800DA5C6++;
                }
            }
        }
    }
}
