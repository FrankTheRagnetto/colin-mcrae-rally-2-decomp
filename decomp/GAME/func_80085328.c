/* car_compute_tyre_forces - Works out, for each wheel, how fast it spins under engine and brakes, how much it slips, and the push the tyre gives the car: past the peak grip the tyre lets go and only the lower sliding grip is left. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { u8 v[4]; } Four;
typedef struct { s32 rx, p4, ry, damp; u8 p10[0x14]; } Whl;
typedef struct {
    u8 p0[0x64];
    Whl w[4];
    u8 pF4[0x180 - 0xF4];
    Vec load[4];
    s32 f1B0;
    u8 p1B4;
    u8 f1B5;
    u8 p1B6[0x328 - 0x1B6];
    Vec f328;
    u8 p334[0x30];
    Vec f364;
    Vec f370;
    u8 p37C[0x30];
    Vec f3AC;
    u8 p3B8[0x30];
    Vec vel[4];
    u8 p418[0x30];
    Vec n;
    u8 p454[0x604 - 0x454];
    Vec force[4];
    u8 p634[0x3C];
    Vec f670[4];
    u8 p6A0[0x72C - 0x6A0];
    s32 f72C;
    u8 p730[0x38];
    s32 f768;
    s32 p76C;
    s32 ratio[29];
    s32 f7E4;
    s32 p7E8;
    s32 f7EC;
    u8 p7F0[0xC];
    s32 f7FC;
    s32 p800;
    s32 tq[4];
    s32 spin[4];
    s32 slipF[4];
    s32 slipS[4];
    u8 p844[0x24];
    s32 f868;
    u8 p86C[0x9F4 - 0x86C];
    s32 f9F4[4];
    s32 fA04[4];
    u8 pA14[0xABE - 0xA14];
    s8 gear;
    s8 fABF;
    u8 pAC0[8];
    u8 fAC8;
    u8 pAC9[0x2D];
    u8 fAF6;
    u8 pAF7[3];
    u8 fAFA;
    u8 pAFB[9];
    u8 fB04[4];
    u8 pB08[0xB];
    u8 fB13[4];
} Car;
typedef struct { u8 p0[0x3EC]; s32 los[4]; s32 f3FC, f400; } Setup;
extern s16 D_80013140[];
extern Four D_8005B480;
extern s32 D_800D6EC0;
extern s32 D_800D6EC4;
extern s32 D_800DB068;
extern s32 D_800DB06C;
extern s32 D_800DB070;
extern s32 D_800DB074;
extern s32 D_800DB078;
extern Vec D_800DB088;
extern Vec D_800DB098;
extern Vec D_800DB0A8;
extern Car *D_800DB1CC;
extern Setup *D_800DB1D0;
extern Vec D_800DB1F8;
s32 math_mul_fixed(s32, s32);
s32 math_reciprocal_fixed(s32);
void math_cross_product(Vec *, Vec *, Vec *);
void math_scale_vector(Vec *, Vec *, s32);
s32 math_divide_vector(Vec *, Vec *, s32);
s32 math_dot_product(Vec *, Vec *);
s32 math_vector_length(Vec *);
s32 func_8003E284(s32);
s16 func_80047868(s32, s32);
void car_resist_sudden_slopes(s32);
void car_lock_axle_wheels(void);
#define car D_800DB1CC

#define SET(v, a, b, c) ((v)->x = (a), (v)->y = (b), (v)->z = (c))
#define ADD(o, a, b) SET(o, (a)->x + (b)->x, (a)->y + (b)->y, (a)->z + (b)->z)
#define ABS(x) ((x) < 0 ? -(x) : (x))
#define FLAT(o, src) \
    math_scale_vector(&t, n, -math_dot_product(n, src)); \
    ADD(&u, src, &t); \
    r = math_divide_vector(o, &u, math_vector_length(&u))
static __inline__ s32 Lock(s32 i) { return (i >= 2) << 16; }
static __inline__ s32 Stop(s32 g, s32 l) { return g && !car->fAFA && car->f768 != l; }
#define FRICTION(i) \
    loss = D_800DB1D0->los[i]; \
    if (car->spin[i] > 0) { \
        car->tq[i] -= i >= 2 ? rear : front; \
        car->tq[i] -= loss; \
    } else if (car->spin[i] < 0) { \
        car->tq[i] += i < 2 ? front : rear; \
        car->tq[i] += loss; \
    }
#define tot loss

#define SPIN(i) \
    old = car->spin[i]; \
    car->spin[i] += math_mul_fixed(car->tq[i], D_800DB06C); \
    lock = (i >= 2) << 16; \
    if (car->gear && !car->fAFA && car->f768 != lock) { \
        if ((car->ratio[car->gear] > 0 && car->spin[i] < 0) || (car->ratio[car->gear] < 0 && car->spin[i] > 0)) car->spin[i] = 0; \
    } else if ((old > 0 && car->spin[i] < 0) || (old < 0 && car->spin[i] > 0)) { \
        car->spin[i] = 0; \
    }
#define SPIN2(i) \
    old = car->spin[i]; \
    car->spin[i] += math_mul_fixed(car->tq[i], D_800DB06C); \
    lock = (i >= 2) << 16; \
    if ((car->gear && !car->fAFA && car->f768 != lock) ? \
        ((car->ratio[car->gear] > 0 && car->spin[i] < 0) || (car->ratio[car->gear] < 0 && car->spin[i] > 0)) \
        : ((old > 0 && car->spin[i] < 0) || (old < 0 && car->spin[i] > 0))) car->spin[i] = 0;
#define SPIN3(i) \
    old = car->spin[i]; \
    car->spin[i] += math_mul_fixed(car->tq[i], D_800DB06C); \
    lock = (i >= 2) << 16; \
    if (car->gear && !car->fAFA && car->f768 != lock) { \
        if (!((car->ratio[car->gear] > 0 && car->spin[i] < 0) || (car->ratio[car->gear] < 0 && car->spin[i] > 0))) continue; \
    } else if (!((old > 0 && car->spin[i] < 0) || (old < 0 && car->spin[i] > 0))) continue; \
    car->spin[i] = 0;
#define SQNORM() math_mul_fixed(math_divide_vector(&car->force[i], &D_800DB0A8, math_vector_length(&D_800DB0A8)), math_divide_vector(&car->force[i], &D_800DB0A8, math_vector_length(&D_800DB0A8)))
#define UNIT() \
    if (D_800DB074 < 0) D_800DB074 = -D_800DB074; \
    D_800DB078 = math_reciprocal_fixed(D_800DB074); \
    math_scale_vector(&D_800DB088, &fwd[i], math_mul_fixed(f, D_800DB078)); \
    math_scale_vector(&D_800DB098, &side[i], math_mul_fixed(fs, D_800DB078)); \
    ADD(&D_800DB0A8, &D_800DB088, &D_800DB098); \
    tot = SQNORM(); \
    do { tot = math_mul_fixed(tot, D_800DB074); } while (0)
#define Sin(a) (D_80013140[(a) & 0xFFF] * 4)
#define Cos(a) (D_80013140[((a) + 0x400) & 0xFFF] * 4)
static __inline__ s32 Lk(s32 v, s32 w) { if (v > 0) return w > v || w < -0x1999; return w < v || w > 0x1999; }
static __inline__ s32 Lk2(s32 v, s32 w) { s32 a = v; if (a > 0) { if (w > a || w < -0x1999) return 1; } else { if (w < v || w > 0x1999) return 1; } return 0; }
static __inline__ void Lk3(s32 i, s32 v) { car->fB13[i] = 0; if (v > 0) { if (car->spin[i] > v || car->spin[i] < -0x1999) car->fB13[i] = 1; } else { if (car->spin[i] < v || car->spin[i] > 0x1999) car->fB13[i] = 1; } }
static __inline__ void Lk4(s32 i, s32 v) { s32 w = v; car->fB13[i] = 0; if (v > 0) { if (car->spin[i] > v || car->spin[i] < -0x1999) car->fB13[i] = 1; } else { if (car->spin[i] < w || car->spin[i] > 0x1999) car->fB13[i] = 1; } }
static __inline__ void Lk5(u8 *q, s32 v, s32 w) { *q = 0; if (v > 0) { if (w > v || w < -0x1999) *q = 1; } else if (w < v || w > 0x1999) *q = 1; }
static __inline__ void Lk6(s32 i, s32 v) { s32 w = v; car->fB13[i] = 0; if (w > 0) { if (car->spin[i] > w || car->spin[i] < -0x1999) car->fB13[i] = 1; } else { if (car->spin[i] < v || car->spin[i] > 0x1999) car->fB13[i] = 1; } }
static __inline__ u8 T1(s32 v, s32 w) { return w > v || w < -0x1999; }
static __inline__ u8 T2(s32 v, s32 w) { return w < v || w > 0x1999; }
static __inline__ void Lk7(s32 i, s32 v) { car->fB13[i] = 0; if (v > 0) { if (T1(v, car->spin[i])) car->fB13[i] = 1; } else { if (T2(v, car->spin[i])) car->fB13[i] = 1; } }
static __inline__ void Lk8(s32 i, s32 v) { s32 w; car->fB13[i] = 0; w = v; if (v > 0) { if (car->spin[i] > v || car->spin[i] < -0x1999) car->fB13[i] = 1; } else { if (car->spin[i] < w || car->spin[i] > 0x1999) car->fB13[i] = 1; } }
static __inline__ void Lk9(s32 i, s32 v) { s32 w; car->fB13[i] = 0; w = v; if (v > 0) { v = car->spin[i]; if (v > w || v < -0x1999) car->fB13[i] = 1; } else { v = car->spin[i]; if (v < w || v > 0x1999) car->fB13[i] = 1; } }
static __inline__ void LkA(s32 i, s32 v) { s32 w; car->fB13[i] = 0; w = v; if (v > 0) { w = car->spin[i]; if (w > v || w < -0x1999) car->fB13[i] = 1; } else { v = car->spin[i]; if (v < w || v > 0x1999) car->fB13[i] = 1; } }
static __inline__ void LkB(s32 i, s32 v) { s32 w = v; car->fB13[i] = 0; if (v > 0) { w = car->spin[i]; if (w > v || w < -0x1999) car->fB13[i] = 1; } else { v = car->spin[i]; if (v < w || v > 0x1999) car->fB13[i] = 1; } }
static __inline__ s32 Sub(s32 v) { return v - 0x4CCC; }
static __inline__ s32 Isin(s32 a) { return D_80013140[a & 0xFFF] * 4; }
static __inline__ s32 Radius(s32 r, s32 a) {
    s32 x = math_mul_fixed(r, Cos(a));
    s32 y = Isin(a);
    return func_8003E284(math_mul_fixed(x, x) + math_mul_fixed(y, y)) * 4;
}

void car_compute_tyre_forces(void) {
    Vec fwd[4];
    Vec side[4];
    Vec t;
    Vec u;
    s32 spd[4];
    Four onF;
    Four onS;
    s32 f = 0;
    s32 fs = 0;
    s32 gs = 0;
    s32 g = 0;
    s32 front, rear;
    s32 lock, ang, rg, x1, y1, g2; s32 loss, tot9, q; s32 i, r, old, s, k, lim, a, rx, ry;
    u8 flag;
    Vec *n;

    onF = D_8005B480;
    onS = D_8005B480;
    n = &car->n;
    if (!(car->f1B0 & 0xFFFF0000) && car->gear) {
        if (car->f72C < 0x1999) {
            front = math_mul_fixed(0x1999, car->f7E4);
            rear = math_mul_fixed(0x1999, 0x10000 - car->f7E4);
        } else {
            front = 0;
            rear = 0;
        }
    } else {
        front = math_mul_fixed(math_mul_fixed(car->f7EC, D_800DB1D0->f3FC), car->f7E4);
        rear = math_mul_fixed(math_mul_fixed(car->f7EC, D_800DB1D0->f400), 0x10000 - car->f7E4);
    }
    if (car->f1B5) rear += car->f7FC;
    if (!car->fAC8 || !car->fAF6) {
        D_800DB06C = math_mul_fixed(D_800D6EC0, 0xA0000);
        for (i = 3; i >= 0; i--) {
            FRICTION(i)
            SPIN(i)
        }
        car_lock_axle_wheels();
        return;
    }
    FLAT(&fwd[0], &car->f370);
    fwd[1] = fwd[0];
    if (r == 0) onF.v[0] = onF.v[1] = 0;
    FLAT(&side[0], &car->f364);
    side[1] = side[0];
    if (r == 0) onS.v[0] = onS.v[1] = 0;
    FLAT(&fwd[2], &car->f3AC);
    fwd[3] = fwd[2];
    if (r == 0) onF.v[2] = onF.v[3] = 0;
    math_cross_product(&D_800DB0A8, &car->f3AC, &car->f328);
    FLAT(&side[2], &D_800DB0A8);
    side[3] = side[2];
    if (r == 0) onS.v[2] = onS.v[3] = 0;
    car->f670[0] = fwd[0];
    car->f670[1] = fwd[2];
    car->f670[2] = side[0];
    car->f670[3] = side[2];
    D_800DB070 = math_mul_fixed(car->f868, D_800D6EC4);
    D_800DB068 = math_mul_fixed(D_800D6EC4, 0xF000);
    D_800DB06C = math_mul_fixed(D_800D6EC0, 0x11113);
    for (i = 3; i >= 0; i--) {
        if (car->fB04[i]) {
            FRICTION(i)
            if (onF.v[i]) {
                spd[i] = math_dot_product(&car->vel[i], &fwd[i]);
                s = spd[i] * 4 - car->spin[i];
                flag = 0;
                if ((spd[i] > 0 && s < 0) || (spd[i] < 0 && s > 0)) flag = 1;
                Lk3(i, spd[i] * 4);
                if (i >= 2 && car->f1B5 && !flag) {
                    car->tq[i] = 0;
                    if (car->spin[i] > 0) car->tq[i] = -rear - loss; else if (car->spin[i] < 0) car->tq[i] = rear + loss;
                } else {
                    f = math_mul_fixed(s, D_800DB068) * 4;
                    if (!(car->f1B0 & 0xFFFF0000)) {
                        lim = car->fA04[i];
                    } else {
                        k = math_mul_fixed(ABS(s), 0x4000);
                        k -= ABS(math_dot_product(&car->vel[i], &side[i]));
                        if (k < 0) k = 0;
                        k = math_mul_fixed(k, 0xCCC) + 0x51E;
                        if (car->w[i].damp) k += math_mul_fixed(0xE666, car->w[i].damp);
                        lim = math_mul_fixed(car->fA04[i], k);
                    }
                    if (f > lim) f = lim;
                    else if (f < -lim) f = -lim;
                    if (car->f1B0 & 0xFFFF0000) q = f / 8; else q = f / 4; if (car->fABF) q = math_mul_fixed(q, 0x1999); car->tq[i] += q;
                }
            }
        }
        SPIN2(i)
    }
    car_lock_axle_wheels();
    for (i = 3; i >= 0; i--) {
        if (car->fB04[i]) {
            if (onF.v[i]) {
                s = spd[i] * 4 - car->spin[i];
                car->slipF[i] = s;
                if (ABS(s) < 0x10000) {
                    g = -math_dot_product(&D_800DB1F8, &fwd[i]);
                    r = math_mul_fixed(spd[i], D_800DB070);
                    if ((g > 0 && r > 0) || (g < 0 && r < 0)) {
                        if (ABS(g) > ABS(r)) g -= r;
                        else g = 0;
                    }
                    if ((car->ratio[car->gear] > 0 && g < 0) || (car->ratio[car->gear] < 0 && g > 0) || car->ratio[car->gear] == 0) {
                        if (car->f7EC == 0) g = 0;
                    }
                }
                f = -math_mul_fixed(math_mul_fixed(s, 0x4000), D_800DB070);
            }
            if (onS.v[i]) {
                s = math_dot_product(&car->vel[i], &side[i]);
                car->slipS[i] = s;
                if (ABS(s) < 0x10000) gs = -math_dot_product(&D_800DB1F8, &side[i]);
                fs = -math_mul_fixed(s, D_800DB070);
            }
            f += g;
            fs += gs;
            if (ABS(f) > 0x10000 && ABS(f) >= ABS(fs)) {
                D_800DB074 = f;
                UNIT();
            } else if (ABS(fs) > 0x10000 && ABS(fs) >= ABS(f)) {
                D_800DB074 = fs;
                UNIT();
            } else {
                math_scale_vector(&D_800DB088, &fwd[i], f);
                math_scale_vector(&D_800DB098, &side[i], fs);
                ADD(&D_800DB0A8, &D_800DB088, &D_800DB098);
                tot = SQNORM();
            }
            if (f < 0) f = -f;
            if (fs < 0) fs = -fs;
            if (i < 2) {
                rx = car->w[i].rx + car->load[i].z;
                ry = car->w[i].ry + car->load[i].z;
            } else {
                rx = Sub(car->w[i].rx) + car->load[i].z;
                ry = Sub(car->w[i].ry) + car->load[i].z;
            }
            if (f < 0x6666) {
                k = math_mul_fixed(car->fA04[i], ry);
                rg = math_mul_fixed(car->f9F4[i], rx);
            } else if (fs < 0x6666) {
                k = car->fA04[i];
                rg = car->f9F4[i];
            } else {
                ang = func_80047868(math_mul_fixed(f, rx) >> 4, fs >> 4);
                x1 = math_mul_fixed(rx, Cos(ang)); k = Sin(ang);
                rg = math_mul_fixed(func_8003E284(math_mul_fixed(x1, x1) + math_mul_fixed(k, k)) * 4, car->f9F4[i]);
                ang = func_80047868(math_mul_fixed(f, ry) >> 4, fs >> 4);
                x1 = math_mul_fixed(ry, Cos(ang)); k = Sin(ang);
                k = math_mul_fixed(func_8003E284(math_mul_fixed(x1, x1) + math_mul_fixed(k, k)) * 4, car->fA04[i]);
            }
            do { if (tot > rg) tot = k; } while (0);
            math_scale_vector(&car->force[i], &car->force[i], tot);
            if (car->w[i].damp) {
                s = math_dot_product(&fwd[i], &car->vel[i]);
                if (s) {
                    f = -math_mul_fixed(s / 4, math_mul_fixed(car->f868, car->w[i].damp));
                    math_scale_vector(&D_800DB0A8, &fwd[i], f);
                    ADD(&car->force[i], &car->force[i], &D_800DB0A8);
                }
            }
        }
    }
    car_resist_sudden_slopes(D_800DB070);
}
