/* gfx_launch_firework - Sends up one firework from a free place in the pool, picking its colours, number of stars, length and whistle at random. About one full burst in a hundred lasts twice as long. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
typedef struct { u8 r, g, b, a; } Col; //=4
typedef struct {
    V3 pos;
    V3 vel;
    V3 trail[20];
    u8 p0[0x1B0];
    s32 f2B8;
    s32 f2BC;
    s32 f2C0;
    s32 f2C4;
    s32 f2C8;
    s32 f2CC;
    Col c[6];
    u8 f2E8;
    u8 f2E9;
    u8 kind;
    s8 snd;
    s32 used;
    s32 type;
    u8 f2F4[20];
    u8 on[3][6][4];
    u8 alt[3][6][4];
    u8 f398;
    u8 big;
    u8 f39A;
    u8 p1[0x1];
} Fw;
extern Fw *D_800D6FE4;
extern u8 D_800D6FE8;
extern Col D_800D7008[];
extern s32 D_800DB7CC;
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
s32 snd_play_effect(s32, s32);
s32 rand(void);
#define RND ((rand() & 0x7FFF) * 2)

void gfx_launch_firework(V3 *pos, V3 *vel, u8 big) {
    s32 n = -1;
    s32 i, j, k, r, cnt, fill;
    Fw *p;

    for (i = 0; i < D_800D6FE8; i++) {
        if (D_800D6FE4[i].used == 0) {
            n = i;
            i = D_800D6FE8;
        }
    }
    if (n >= 0) {
        p = &D_800D6FE4[n];
        p->used = 1;
        p->pos = *pos;
        p->vel = *vel;
        p->f2E8 = 0;
        p->f2E9 = 0;
        for (i = 0; i < 20; i++) {
            p->trail[i] = p->pos;
            p->f2F4[i] = 0;
        }
        p->f39A = 0;
        p->f2BC = big ? math_mul_fixed(RND, 0xA0000) + 0x50000 : 0x190000;
        p->f2C4 = 0xA3D;
        p->f2C8 = math_mul_fixed(0x106, 0x60000);
        p->kind = rand() % 6;
        p->c[0] = D_800D7008[p->kind];
        p->c[0].a = 1;
        p->c[1] = p->c[0];
        p->c[2] = p->c[0];
        p->c[3] = D_800D7008[rand() % 6];
        p->c[3].a = 1;
        p->c[5] = D_800D7008[rand() % 6];
        p->c[5].a = 1;
        p->c[4] = D_800D7008[rand() % 6];
        p->c[4].a = 1;
        r = RND;
        if (big) {
            if (r > 0x10000) p->type = 0;
            else p->type = 1;
        } else {
            if (r > 0x7FFF) p->type = 2;
            else p->type = 1;
        }
        if (p->type == 1) {
            r = math_mul_fixed((rand() % 9 + 1) << 16, 0x1999);
            if (RND > 0xFD70) {
                p->big = 1;
                r = math_mul_fixed(r, 0x20000);
            } else {
                p->big = 0;
            }
            cnt = 0;
            for (i = 0; i < 3; i++) {
                for (j = 0; j < 6; j++) {
                    for (k = 0; k < 4; k++) {
                        if (r >= RND) {
                            p->on[i][j][k] = 1;
                            cnt++;
                        } else {
                            p->on[i][j][k] = 0;
                        }
                        if (RND > 0x8000) p->alt[i][j][k] = 1;
                        else p->alt[i][j][k] = 0;
                    }
                }
            }
            fill = math_div_fixed(cnt << 16, 0x480000);
            p->f2C0 = math_mul_fixed(0xF0000, fill) + 0xA0000;
            p->f2B8 = math_mul_fixed(0xCCC, 0x10000 - fill) + 0x11EB;
            p->f398 = 1;
            if (p->big) {
                p->f2CC = p->f2C0;
                p->f2C0 = math_mul_fixed(p->f2C0, 0x20000);
            }
        } else {
            for (i = 0; i < 3; i++) {
                for (j = 0; j < 6; j++) {
                    for (k = 0; k < 4; k++) p->on[i][j][k] = 0;
                }
            }
            p->f2C0 = 0x50000;
            p->f2B8 = 0x11EB;
            p->f398 = 0;
        }
        snd_play_effect(D_800DB7CC + 10, 0xCCC);
        if (RND >= 0x199A) {
            p->snd = snd_play_effect(rand() % 2 + D_800DB7CC, math_mul_fixed(0x4000, RND) + 0x4000);
        } else {
            p->snd = -1;
        }
    }
}
