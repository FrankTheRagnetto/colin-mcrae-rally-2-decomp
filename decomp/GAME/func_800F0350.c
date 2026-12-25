/* gfx_update_fireworks - Moves every firework one step: the rocket climbs leaving sparks, then bursts with a bang and a coloured flash or splits into one to four smaller ones, and the stars fall and die. */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
typedef struct { s32 x, y, z; } V;
typedef struct { u8 r, g, b, a; } Col;
typedef struct {
    V pos, vel; V trail[20]; V a[3][6], b[3][6];
    s32 speed, t2BC, t2C0, g2C4, g2C8; u8 p2CC[0x1C]; s8 n, idx; u8 col; s8 snd;
    s32 state, kind; u8 spark[20]; u8 p308[0x90]; u8 burst, p399, blink, p39B;
} Rocket;
extern Rocket *D_800D6FE4;
extern u8 D_800D6FE8;
extern V **D_800D6FF8;
extern Col D_800D7020[];
extern Col D_800DB7C8;
extern s32 D_800DB7CC;
extern s32 D_800DB7D0;
s32 math_mul_fixed(s32, s32);
void math_scale_vector(V *, V *, s32);
void math_divide_vector(V *, V *, s32);
s32 math_dot_product(V *, V *);
s32 math_vector_length(V *);
u8 snd_is_playing(s32);
void snd_stop_effect(s32);
s32 rand(void);
void gfx_launch_firework(Rocket *, V *, s32);
#define ADD(d, a, b) (d)->x = (a)->x + (b)->x; (d)->y = (a)->y + (b)->y; (d)->z = (a)->z + (b)->z
#define SUB(d, a, b) (d)->x = (a)->x - (b)->x; (d)->y = (a)->y - (b)->y; (d)->z = (a)->z - (b)->z
#define RND() ((rand() & 0x7FFF) * 2)
#define RANDV(v) do { (v).x = SRND(); (v).y = SRND(); (v).z = SRND(); } while (0)
#define SRND() (RND() > 0x8000 ? -RND() : RND())

static inline void play(s32 a, s32 b) { snd_play_effect(a + b, 0x10000); }

void gfx_update_fireworks(void) {
    V old, d, p, dir, q;
    s32 k, i, j, n;
    Rocket *r;

    for (k = 0; k < D_800D6FE8; k++) {
        r = &D_800D6FE4[k];
        switch (r->state) {
        case 1:
            r->vel.y -= r->g2C4;
            old = r->pos;
            ADD(&r->pos, &r->pos, &r->vel);
            SUB(&d, &old, &r->pos);
            math_divide_vector(&dir, &d, math_vector_length(&d));
            for (i = 0; i < 4; i++) {
                math_scale_vector(&p, &d, RND());
                (r->idx + r->trail)->x = r->pos.x + p.x;
                (r->idx + r->trail)->y = r->pos.y + p.y;
                (r->idx + r->trail)->z = r->pos.z + p.z;
                RANDV(q);
                math_scale_vector(&q, &q, 0xCCC);
                math_scale_vector(&p, &dir, math_dot_product(&q, &dir));
                SUB(&q, &q, &p);
                ADD(r->trail + r->idx, r->trail + r->idx, &q);
                if (RND() > 0x8000) {
                    r->spark[r->idx] = 1;
                } else {
                    r->spark[r->idx] = 0;
                }
                r->idx++;
                if (r->idx >= 20) {
                    r->idx -= 20;
                }
            }
            r->n += 4;
            if (r->n >= 20) {
                r->n = 19;
            }
            r->t2BC -= 0x10000;
            if (r->t2BC <= 0) {
                if (r->snd != -1 && snd_is_playing(r->snd)) {
                    snd_stop_effect(r->snd);
                }
                r->state = 2;
                D_800DB7D0 = 0x10000;
                D_800DB7C8 = D_800D7020[r->col];
                if (r->burst) {
                    for (i = 0; i < 3; i++) {
                        for (j = 0; j < 3; j++) {
                            r->a[i][j].x = r->a[i][j].y = r->a[i][j].z = 0;
                            r->a[i][j + 3].x = r->a[i][j + 3].y = r->a[i][j + 3].z = 0;
                            math_scale_vector(&r->b[i][j], &D_800D6FF8[i][j], r->speed + math_mul_fixed(RND(), 0xA3D));
                            math_scale_vector(&r->b[i][j], &r->b[i][j], 0x60000);
                            r->b[i][j + 3] = r->b[i][j];
                            r->b[i][j + 3].y = -r->b[i][j].y;
                        }
                    }
                    play(rand() % 6, D_800DB7CC + 2);
                } else if (r->kind == 2) {
                    n = rand() % 4 + 1;
                    for (i = 0; i < n; i++) {
                        RANDV(p);
                        math_scale_vector(&p, &p, 0xE666);
                        gfx_launch_firework(r, &p, 1);
                    }
                }
            }
            break;
        case 2:
            if (r->n > 0) {
                r->idx += 4;
                r->n -= 4;
                if (r->idx >= 20) {
                    r->idx -= 20;
                }
            }
            for (i = 0; i < 3; i++) {
                for (j = 0; j < 6; j++) {
                    r->b[i][j].y -= r->g2C8;
                    ADD(r->a[i] + j, r->a[i] + j, r->b[i] + j);
                }
            }
            r->t2C0 -= 0x10000;
            r->blink = r->blink == 0;
            if (r->t2C0 <= 0) {
                r->state = 0;
            }
            break;
        }
    }
}
