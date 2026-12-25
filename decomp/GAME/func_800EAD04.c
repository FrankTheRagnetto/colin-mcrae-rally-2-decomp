/* ai_apply_rival_tyre_forces - Works out wheel spin, braking and the push of each tyre of a rival car on the road; on expert, two arcade races secretly give rivals extra sideways grip. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { u8 p0[0x64]; } Pad64;
typedef struct { s32 a, b, c, d; u8 p[0x14]; } Wheel;
typedef struct {
    u8 p0[0x64]; Wheel wheel[4]; u8 p1[0x188 - 0xF4]; struct { s32 x, y, z; } grip[4 - 1]; s32 f1AC; s32 f1B0; u8 f1B4, f1B5; u8 p2[0x328 - 0x1B6];
    V up; u8 p3[0x364 - 0x334]; V right, fwd; u8 p4[0x3AC - 0x37C]; V front; u8 p5[0x3E8 - 0x3B8]; V arm[8]; u8 p6[0x604 - 0x448];
    V force[4]; u8 p7[0x748 - 0x634]; s32 f748; u8 p8[0x1C]; s32 f768, f76C; s32 f770[8]; s32 f790[8]; u8 p9[0x7E4 - 0x7B0];
    s32 f7E4, f7E8, f7EC; u8 pA[0xC]; s32 f7FC, f800; s32 tq[4], spin[4], slip[4], side[4]; u8 pB[0x868 - 0x844]; s32 f868;
    u8 pC[0x9F4 - 0x86C]; s32 lim1[4], lim2[4]; u8 pD[0xABE - 0xA14]; s8 gear; u8 pE[0xAFA - 0xABF]; u8 fAFA;
} Car;
typedef struct { u8 p0[0x3EC]; s32 drag[4]; s32 f3FC, f400; } Setup;
extern s16 D_80013140[];
extern s32 D_800D6EC0;
extern s32 D_800D6EC4;
extern Car *D_800DB1CC;
extern Setup *D_800DB1D0;
s32 math_mul_fixed(s32, s32);
s32 math_reciprocal_fixed(s32);
void math_cross_product(V *, V *, V *);
void math_scale_vector(V *, V *, s32);
s32 math_divide_vector(V *, V *, s32);
s32 math_dot_product(V *, V *);
s32 math_vector_length(V *);
u8 race_get_difficulty(void);
u8 race_get_arcade_level(void);
u8 race_get_arcade_race(void);
s32 func_8003E284(s32);
s32 func_80047868(s32, s32);
#define C D_800DB1CC
#define MUL math_mul_fixed
#define ABS(v) ((v) < 0 ? -(v) : (v))
#define ADD(d, a, b) (d).x = (a).x + (b).x; (d).y = (a).y + (b).y; (d).z = (a).z + (b).z
#define NORM() math_divide_vector(&C->force[i], &r, math_vector_length(&r))

void ai_apply_rival_tyre_forces(void) {
    s32 v[4];
    V fw[2], sd[2];
    V t1, t2, p, q, r;
    s32 back, k1, k2, k3, lim;
    s32 front, i, a, b, d, e, g, h, m, n, k, w, old, s1, s2, f, rear, u, t, n2, k9, d2, e2, g2, t9, c, z1, z2, z3, z4, j;
    s16 ang;
    u8 flip;

    if (!(C->f1B0 & 0xFFFF0000) && C->gear != 0) {
        back = MUL(0x1999, C->f7E4);
        front = MUL(0x1999, 0x10000 - C->f7E4);
    } else {
        back = MUL(MUL(C->f7EC, D_800DB1D0->f3FC), C->f7E4);
        front = MUL(MUL(C->f7EC, D_800DB1D0->f400), 0x10000 - C->f7E4);
    }
    if (C->f1B5) {
        front += C->f7FC;
    }
    fw[0] = C->fwd;
    sd[0] = C->right;
    fw[1] = C->front;
    math_cross_product(&sd[1], &C->front, &C->up);
    math_divide_vector(&sd[1], &sd[1], math_vector_length(&sd[1]));
    k1 = MUL(C->f868, D_800D6EC4);
    k2 = MUL(D_800D6EC4, 0xF000);
    k3 = MUL(D_800D6EC0, 0x11113);
    lim = ABS(MUL(C->f748, C->f790[C->gear]));
    for (i = 3; i >= 0; i -= 2) {
        if (i < 2) {
            t1 = fw[0];
        } else {
            t1 = fw[1];
        }
        n = D_800DB1D0->drag[i];
        if (C->spin[i] > 0) {
            t = C->tq[i];
            C->tq[i] = i >= 2 ? t - front : t - back;
            C->tq[i] -= n;
        } else if (C->spin[i] < 0) {
            t = C->tq[i];
            C->tq[i] = i < 2 ? t + back : t + front;
            C->tq[i] += n;
        }
        v[i] = math_dot_product(&C->arm[i], &t1);
        d = (v[i] << 2) - C->spin[i];
        flip = 0;
        if ((v[i] > 0 && d < 0) || (v[i] < 0 && d > 0)) {
            flip = 1;
        }
        if (i >= 2 && C->f1B5 && !flip) {
            C->tq[i] = 0;
            if (C->spin[i] > 0) {
                C->tq[i] = -front - n;
            } else if (C->spin[i] < 0) {
                C->tq[i] = front + n;
            }
        } else {
            a = MUL(d, k2) << 2;
            if (!(C->f1B0 & 0xFFFF0000)) {
                d = C->lim2[i];
            } else {
                m = MUL(ABS(d), 0x4000);
                m -= ABS(math_dot_product(&C->arm[i], &sd[i]));
                if (m < 0) {
                    m = 0;
                }
                m = MUL(m, 0xCCC) + 0x51E;
                if (C->wheel[i].d != 0) {
                    m += MUL(0xE666, C->wheel[i].d);
                }
                d = MUL(C->lim2[i], m);
            }
            z4 = a > d;
            z1 = -d;
            if (z4) {
                a = d;
            } else if (a < z1) {
                a = z1;
            }
            if (C->f1B0 & 0xFFFF0000) {
                f = a / 8;
            } else {
                f = a / 4;
            }
            C->tq[i] += f;
        }
        old = C->spin[i];
        C->spin[i] += MUL(C->tq[i], k3);
        if (C->spin[i] > lim) {
            C->spin[i] = lim;
        } else if (C->spin[i] < -lim) {
            C->spin[i] = -lim;
        }
        rear = (i >= 2) << 16;
        if (C->gear != 0 && C->fAFA == 0 && C->f768 != rear) {
            if ((C->f770[C->gear] > 0 && C->spin[i] < 0) || (C->f770[C->gear] < 0 && C->spin[i] > 0)) {
                C->spin[i] = 0;
            }
        } else if ((old > 0 && C->spin[i] < 0) || (old < 0 && C->spin[i] > 0)) {
            C->spin[i] = 0;
        }
    }
    v[0] = v[1];
    v[2] = v[3];
    C->tq[0] = C->tq[1];
    C->tq[2] = C->tq[3];
    C->spin[0] = C->spin[1];
    C->spin[2] = C->spin[3];
    for (i = 3; i >= 0; i -= 2) {
        if (i < 2) {
            t1 = fw[0];
        } else {
            t1 = fw[1];
        }
        if (i < 2) {
            t2 = sd[0];
        } else {
            t2 = sd[1];
        }
        d2 = (v[i] << 2) - C->spin[i];
        C->slip[i] = d2;
        a = -MUL(MUL(d2, 0x4000), k1);
        d2 = math_dot_product(&C->arm[i], &t2);
        C->side[i] = d2;
        b = -MUL(d2, k1);
        if (ABS(a) > 0x10000 && ABS(a) >= ABS(b)) {
            m = ABS(a);
            k9 = math_reciprocal_fixed(m);
            math_scale_vector(&p, &t1, MUL(a, k9));
            math_scale_vector(&q, &t2, MUL(b, k9));
            ADD(r, p, q);
            n = MUL(MUL(NORM(), NORM()), m);
        } else if (ABS(b) > 0x10000 && ABS(b) >= ABS(a)) {
            m = ABS(b);
            k9 = math_reciprocal_fixed(m);
            math_scale_vector(&p, &t1, MUL(a, k9));
            math_scale_vector(&q, &t2, MUL(b, k9));
            ADD(r, p, q);
            n = MUL(MUL(NORM(), NORM()), m);
        } else {
            math_scale_vector(&p, &t1, a);
            math_scale_vector(&q, &t2, b);
            ADD(r, p, q);
            n = MUL(NORM(), NORM());
        }
        a = ABS(a);
        b = ABS(b);
        if (i < 2) {
            s1 = C->wheel[i].a + C->grip[i].x;
            s2 = C->wheel[i].c + C->grip[i].x;
        } else {
            s32 x = C->wheel[i].a - 0x4CCC;
            s32 y = C->wheel[i].c - 0x4CCC;

            s1 = x + C->grip[i].x;
            s2 = y + C->grip[i].x;
        }
        if (race_get_difficulty() == 2) {
            if (race_get_arcade_level() == 0 && race_get_arcade_race() == 1) {
                s2 = MUL(s2, 0x18000);
                s1 = MUL(s1, 0x18000);
            }
            if (race_get_arcade_level() == 0 && race_get_arcade_race() == 2) {
                s2 = MUL(s2, 0x13333);
                s1 = MUL(s1, 0x13333);
            }
        }
        if (a < 0x6666) {
            g2 = MUL(C->lim2[i], s2);
            h = MUL(C->lim1[i], s1);
        } else if (b < 0x6666) {
            g2 = C->lim2[i];
            h = C->lim1[i];
        } else {
            u = b >> 4;
            ang = func_80047868(MUL(a, s1) >> 4, u);
            c = MUL(s1, D_80013140[(ang + 0x400) & 0xFFF] << 2);
            g2 = D_80013140[ang & 0xFFF] << 2;
            h = MUL(func_8003E284(MUL(c, c) + MUL(g2, g2)) << 2, C->lim1[i]);
            ang = func_80047868(MUL(a, s2) >> 4, u);
            c = MUL(s2, D_80013140[(ang + 0x400) & 0xFFF] << 2);
            g2 = D_80013140[ang & 0xFFF] << 2;
            g2 = MUL(func_8003E284(MUL(c, c) + MUL(g2, g2)) << 2, C->lim2[i]);
        }
        if (n > h) {
            n = g2;
        }
        math_scale_vector(&C->force[i], &C->force[i], n);
        if (C->wheel[i].d != 0) {
            d2 = math_dot_product(&t1, &C->arm[i]);
            if (d2 != 0) {
                math_scale_vector(&r, &t1, -MUL(d2 / 4, MUL(C->f868, C->wheel[i].d)));
                ADD(*(C->force + i), *(C->force + i), r);
            }
        }
    }
    C->slip[0] = C->slip[1];
    C->slip[2] = C->slip[3];
    C->force[0] = C->force[1];
    C->force[2] = C->force[3];
}
