/* car_update_suspension - Moves each wheel's suspension one step as a spring with a damper, pushed by bumps in the ground, and stops it at its lower limit. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 x, y, z, w; } V;
typedef struct {
    u8 p0[0x244]; V3 pos[10]; V3 old[4]; V3 prev[4]; u8 p31C[0x3D4]; s32 f6F0; u8 p6F4[0x19C]; s32 h[4]; u8 p8A0[0xD0]; s32 vel[4]; s32 off[4]; s32 k[4]; s32 damp[4]; u8 p9B0[0x146]; u8 on;
} Car;
extern s32 D_800D6EC0;
extern s32 D_800D6EC4;
extern Car *D_800DB1CC;
s32 math_mul_fixed(s32, s32);
void math_rotate_vector_inverse(V *, V *, s32);
void car_update_suspension(void) {
    V a, b, c, d;
    s32 i, t, x, y;
    for (i = 0; i < 4; i++) {
        if (D_800DB1CC->on && __builtin_abs(D_800DB1CC->h[i] - D_800DB1CC->pos[i].y) < 0x4CCC
            && (D_800DB1CC->prev[i].x != 0 || D_800DB1CC->prev[i].y != 0 || D_800DB1CC->prev[i].z != 0)) {
            Car *w = (Car *)(i * sizeof(V3) + (u32)D_800DB1CC);
            V3 *p = w->old;
            V3 *q = w->prev;
            V3 *r = w->pos;
            a.x = p->x - q->x;
            a.y = p->y - q->y;
            a.z = p->z - q->z;
            b.x = r->x - p->x;
            b.y = r->y - p->y;
            b.z = r->z - p->z;
            c.x = b.x - a.x;
            c.y = b.y - a.y;
            c.z = b.z - a.z;
            math_rotate_vector_inverse(&d, &c, D_800DB1CC->f6F0);
            t = d.y;
            t = math_mul_fixed(t, math_mul_fixed(0x9C28, D_800D6EC4));
            if (t > 0) D_800DB1CC->vel[i] -= t;
        }
        x = math_mul_fixed(D_800DB1CC->k[i], D_800DB1CC->off[i]);
        y = math_mul_fixed(D_800DB1CC->damp[i], D_800DB1CC->vel[i]);

        D_800DB1CC->vel[i] += math_mul_fixed(D_800D6EC0, -x - y);
        D_800DB1CC->off[i] += math_mul_fixed(D_800D6EC0, D_800DB1CC->vel[i]);
        if (D_800DB1CC->off[i] < -0x3333) {
            D_800DB1CC->off[i] = -0x3333;
            if (D_800DB1CC->vel[i] < 0) D_800DB1CC->vel[i] = 0;
        }
    }
}
