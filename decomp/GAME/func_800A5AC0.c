/* gfx_spawn_exhaust_and_engine_smoke - Makes the first car's exhaust smoke, the flames that shoot from the exhaust pipes, and the smoke rising from a damaged engine. */
#define OROR ||
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { u8 pad0[0x24]; V pos; } Mat;
typedef struct { u8 pad0[0x404]; s32 x404; } Eng;
typedef struct {
    u8 pad0[0x31C]; V x31C; V x328; u8 pad334[0x90]; s32 x3C4, x3C8, x3CC; u8 pad3D0[0x3C]; V x40C; u8 pad418[0x2D8];
    void *x6F0; Mat *x6F4; u8 pad6F8[0x60]; s32 x758; u8 pad75C[0x35E]; s8 xABA;
} Car;
typedef struct { V a, b; } Seg;
extern V D_800D70F0[];
#define SEG ((Seg *)(D_800D70F0 - 1))
extern Eng *D_800DB634[];
extern Car *D_800DE5D0[];
extern s32 D_800DEB00[];
extern V D_800DEB40[];
extern V *D_800DEB50[][2];
extern u8 D_800DEB58[];
extern void *D_800DEB60[][2];
extern u8 D_800DEC68[];
extern s32 D_800DED38[];
s32 math_mul_fixed(s32, s32);
void math_rotate_vector(V *, V *, void *);
void math_scale_vector(V *, V *, s32);
void gfx_switch_glow(void *, s8);
void gfx_set_glow_brightness(void *, s32);
s32 rand(void);
void gfx_spawn_particle(s32, V *, V *, s32, s32, s32, s32, s32 *);

void gfx_spawn_exhaust_and_engine_smoke(s32 arg0) {
    V p, pos, vel, t, q;
    V *pa, *pb, *tab;
    Car *car;
    s32 i, a, b, speed, lat, heat, kind, r, r2, n, m;

    if (arg0 > 0 OROR D_800DEB50[arg0][0] == 0) {
        return;
    }
    car = D_800DE5D0[arg0];
    D_800DEB00[arg0]--;
    if (D_800DEB00[arg0] < 0) {
        D_800DEB00[arg0] = 0;
    }
    speed = math_mul_fixed(0x28F, car->x758);
    if (speed < 0) {
        speed = -speed;
    }
    a = car->x3C4;
    b = car->x3CC;
    if (a < 0) {
        a = -a;
    }
    if (b < 0) {
        lat = a - b;
    } else {
do { do {         lat = a + b; } while (0); } while (0);
    }
    heat = math_mul_fixed(0x15E0000, D_800DB634[car->xABA]->x404) >> 16;
    heat = 0x17C - heat;
    if (heat > 0xFF) {
        heat = 0xFF;
    }
    if (heat < 0) {
        heat = 0;
    }
    for (i = 0; i < 2; i++) {
        if (D_800DEB50[arg0][i] != 0) {
            if (speed >= 0xCCD && lat < 0x28F) {
                math_rotate_vector(&D_800DEB40[arg0], D_800DEB50[arg0][i], car->x6F0);
                pos.x = car->x6F4->pos.x;
                pos.y = car->x6F4->pos.y;
                pos.z = car->x6F4->pos.z;
                D_800DEB40[arg0].x += pos.x;
                D_800DEB40[arg0].y += pos.y;
                D_800DEB40[arg0].z += pos.z;
                kind = heat > 0x50;
                t.x = car->x40C.x;
                t.y = car->x40C.y;
                t.z = car->x40C.z;
                math_scale_vector(&vel, &car->x31C, -speed);
                vel.x += t.x;
                vel.y += t.y;
                vel.z += t.z;
                math_mul_fixed((rand() & 0x7FFF) * 2, 0x3D7);
                gfx_spawn_particle(kind, &D_800DEB40[arg0], &vel, D_800DEB40[arg0].y - 0x10000, 0, 0, 0, 0);
            }
            if (D_800DEC68[arg0] != 0) {
                D_800DEB58[arg0] = D_800DED38[arg0];
            }
            if (heat > 0x50 && lat < 0x5CCCC) {
                heat -= rand() % 20;
                if (rand() % 5) {
                    return;
                }
                r = (rand() & 0x7FFF) * 2;
m = rand();
n = m % 4; tab = D_800D70F0; n *= 24; pb = (V *)(n + (u32)tab); tab--; pa = (V *)(n + (u32)tab);
                p.x = pb->x - pa->x;
                p.y = pb->y - pa->y;
                p.z = pb->z - pa->z;
                math_scale_vector(&p, &p, r);
                p.x = pa->x + p.x;
                p.y = pa->y + p.y;
                p.z = pa->z + p.z;
                math_rotate_vector(&q, &p, car->x6F0);
                pos.x = car->x6F4->pos.x;
                pos.y = car->x6F4->pos.y;
                pos.z = car->x6F4->pos.z;
speed = 0x1999;
q.x += pos.x;
q.y += pos.y;
q.z += pos.z;
q.y -= 0x3333;
math_scale_vector(&vel, &car->x328, 0x1999);
do { do { math_mul_fixed((rand() & 0x7FFF) * 2, 0x3D7);
gfx_spawn_particle(2, &q, &vel, q.y - 0x10000, 0, 0, 0, 0); } while (0); } while (0);
            }
        }
    }
    if (D_800DEB58[arg0] != 0) {
        D_800DEB58[arg0]--;
        for (i = 0; i < 2; i++) {
            if (D_800DEB50[arg0][i] != 0) {
                math_rotate_vector(&D_800DEB40[arg0], D_800DEB50[arg0][i], car->x6F0);
                math_scale_vector(&vel, &car->x31C, -speed);
                t.x = 0;
                t.y = 0;
                t.z = 0;
                D_800DEC68[arg0] = 0;
                gfx_spawn_particle(3, &t, &vel, 0xFF9C0000, 0, 0, 0, &arg0);
                D_800DEB00[arg0] = 100;
                r2 = rand() & 0x7FFF;
                if (D_800DEB60[arg0][i] != 0) {
                    gfx_set_glow_brightness(D_800DEB60[arg0][i], r2);
                    gfx_switch_glow(D_800DEB60[arg0][i], 1);
                }
            }
        }
    }
}

