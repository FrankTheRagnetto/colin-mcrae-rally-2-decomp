/* gfx_draw_fireworks - Draws the fireworks: the rising rocket, its fading trail of sparks, and the burst, whose stars twinkle between two colours. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
typedef struct { u8 r, g, b, a; } Col; //=4
typedef struct {
    V3 pos;
    V3 vel;
    V3 trail[20];
    V3 pt[3][6];
    u8 p0[0xD8];
    s32 f2B8;
    s32 f2BC;
    s32 f2C0;
    s32 f2C4;
    s32 f2C8;
    s32 f2CC;
    Col c[6];
    s8 n;
    s8 head;
    u8 kind;
    s8 snd;
    s32 type;
    s32 f2F0;
    u8 blink[20];
    u8 on[3][6][4];
    u8 alt[3][6][4];
    u8 f398;
    u8 big;
    u8 phase;
    u8 p1[0x1];
} Fw;
typedef struct {
    V3 pos;
    u8 p0[0x10];
    Col col;
} Spr;
extern Fw *D_800D6FE4;
extern u8 D_800D6FE8;
extern s32 D_800D6FEC;
extern Spr *D_800D6FF0;
extern Spr *D_800D6FF4;
s32 math_mul_fixed(s32, s32);
void gfx_queue_sprite(Spr *, s32);
void gfx_compute_firework_colour(Fw *, Col *, Col *, Col *);
#define STAR(m) \
    s = D_800D6FF4; \
    s->pos.x = p->pos.x + v.x; \
    s->pos.y = p->pos.y + v.y; \
    s->pos.z = p->pos.z + v.z; \
    if ((p->alt[j][k][m] && !p->phase) || (!p->alt[j][k][m] && p->phase)) s->col = c1; \
    else s->col = c2; \
    gfx_queue_sprite(D_800D6FF4, D_800D6FEC);

void gfx_draw_fireworks(void) {
    Col c1, c2, c3;
    V3 a, b, v;
    s32 i, j, k, n, f;
    Fw *p;
    Spr *s;

    for (i = 0; i < D_800D6FE8; i++) {
        p = &D_800D6FE4[i];
        switch (p->type) {
        case 1:
            D_800D6FF0->pos = p->pos;
            D_800D6FF0->col = p->c[0];
            gfx_queue_sprite(D_800D6FF0, D_800D6FEC);
            n = 0;
            break;
        case 2:
            gfx_compute_firework_colour(p, &c1, &p->c[2], &p->c[3]);
            gfx_compute_firework_colour(p, &c2, &p->c[4], &p->c[5]);
            if (p->f398) {
                for (j = 0; j < 3; j++) {
                    for (k = 0; k < 6; k++) {
                        v = p->pt[j][k];
                        if (p->on[j][k][0]) {
                            STAR(0)
                        }
                        if (p->on[j][k][1]) {
                            v.x = -v.x;
                            STAR(1)
                        }
                        if (p->on[j][k][2]) {
                            v.z = -v.z;
                            STAR(2)
                        }
                        if (p->on[j][k][3]) {
                            v.x = -v.x;
                            STAR(3)
                        }
                    }
                }
            }
            n = 20 - p->n;
            break;
        }
        if (p->type != 0) {
            n += p->head;
            f = 0x3333;
            if (n >= 20) n -= 20;
            a.x = p->c[1].r << 16;
            a.y = p->c[1].g << 16;
            a.z = p->c[1].b << 16;
            b = a;
            b.x += 0x640000;
            b.y += 0x640000;
            b.z += 0x640000;
            for (j = 0; j < p->n; j += 4) {
                c1.r = math_mul_fixed(a.x, f) >> 16;
                c1.g = math_mul_fixed(a.y, f) >> 16;
                c1.b = math_mul_fixed(a.z, f) >> 16;
                c1.a = 1;
                c3.r = math_mul_fixed(b.x, f) >> 16;
                c3.g = math_mul_fixed(b.y, f) >> 16;
                c3.b = math_mul_fixed(b.z, f) >> 16;
                c3.a = 1;
                f += 0x3333;
                for (k = 0; k < 4; k++) {
                    if (p->blink[n]) D_800D6FF4->col = c3;
                    else D_800D6FF4->col = c1;
                    D_800D6FF4->pos = p->trail[n];
                    n++;
                    if (n >= 20) n -= 20;
                    gfx_queue_sprite(D_800D6FF4, D_800D6FEC);
                }
            }
        }
    }
}
