/* car_fire_cheat_shot - With one of the bonus cheats on, fires a shot from the front of the car when the handbrake is pressed. Each car can have three in flight and must wait about two thirds of a second between shots. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 x, y, z; } V;
typedef struct { u8 p0[0x244]; V a, b; u8 p1[0x31C - 0x25C]; V c, d; u8 p2[0x3C4 - 0x334]; V e; u8 p3[0x728 - 0x3D0]; s32 u728; } C;
extern u8 D_800EFA70[];
extern s32 D_800EFA84[];
extern s32 D_800EFA9C[];
extern V D_800EFAE4[];
extern V D_800EFBBC[];
C *car_get(s32);
void math_scale_vector(V *, V *, s32);
s32 math_dot_product(V *, V *);

void car_fire_cheat_shot(u8 arg0) {
    V v, w, t;
    s32 i, k;
    V *q, *p, *r, *d; /* r: set and never read, only keeps the loop pass count */
    u8 done;
    C *c;
    if (D_800EFA84[arg0] == 0) {
        done = 0;
        for (i = 0; i < 3 && !done; i++) {
            k = i + arg0 * 3;
            if (D_800EFA70[k] == 0) {
                c = car_get(arg0);
                math_scale_vector(&v, &c->d, c->u728);
                t.x = c->b.x - c->a.x;
                t.y = c->b.y - c->a.y;
                t.z = c->b.z - c->a.z;
                math_scale_vector(&t, &t, 0x8000);
                q = &D_800EFBBC[k];
                r = &D_800EFAE4[k];
                w.x = c->a.x + t.x;
                w.y = c->a.y + t.y;
                w.z = c->a.z + t.z;
                d = &D_800EFAE4[k];
                d->x = v.x + w.x;
                d->y = v.y + w.y;
                d->z = v.z + w.z;
                p = &c->c;
                math_scale_vector(q, p, 0xCCCC);
                q->x += c->e.x;
                q->y += c->e.y;
                q->z += c->e.z;
                math_scale_vector(q, p, math_dot_product(p, q));
                D_800EFA9C[k] = 0x300000;
                D_800EFA84[arg0] = 0x100000;
                done = D_800EFA70[k] = 1;
            }
        }
    }
}
