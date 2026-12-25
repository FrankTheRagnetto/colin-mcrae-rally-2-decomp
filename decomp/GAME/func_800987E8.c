/* car_scrape_underside - When the springs of all four wheels are past their limit and the belly meets hard ground, throws sparks, adds damage under the middle of the car, plays a scrape and slows it slightly. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
typedef struct { V3 r[3]; } M3;
typedef struct {
    u8 p0[0x244];
    V3 a;
    u8 p1[0x18];
    V3 b;
    u8 p2[0x30];
    V3 c;
    u8 p3[0x114];
    V3 vel;
    u8 p4[0x78];
    V3 n;
    u8 p5[0x2D8];
    s32 speed;
    u8 p6[0x200];
    s32 lim[4];
    u8 p7[0x30];
    s32 w[4];
    s32 load[4];
    u8 p8[0xBA];
    u16 surf[4];
    u8 p9[0x68];
    s8 id;
    u8 pA[0x3B];
    u8 on;
} Car;
typedef struct {
    u8 p0[0x22C];
    s32 f22C;
} Obj;
extern s32 D_800DB5E4[];
extern Obj *D_800DB634[];
s32 math_mul_fixed(s32, s32);
void math_cross_product(V3 *, V3 *, V3 *);
void math_scale_vector(V3 *, V3 *, s32);
void math_divide_vector(V3 *, V3 *, s32);
s32 math_dot_product(V3 *, V3 *);
s32 math_vector_length(V3 *);
s32 race_get_view_count(void);
s32 sys_get_clock_hundredths(void);
void gfx_spawn_impact_particles(s32, V3 *, Car *, M3 *, s32, s32);
void car_apply_damage_to_parts(Car *);
void pad_vibrate_on_impact(Car *, V3 *, s32);
void snd_play_body_scrape(s32, s32, u8, s32);

static inline u8 isRough(s16 v) {
    u8 r = 0;
    switch (v) {
    case 0: case 5: case 6: case 7: case 8: case 9: case 10: case 15: case 23: case 24: case 26: case 27:
        r = 1;
        break;
    }
    return r;
}

static inline s32 clampMin(s32 v, s32 lo) {
    s32 r = v;
    if (r < lo) r = lo;
    return r;
}

void car_scrape_underside(Car *car) {
    M3 m;
    V3 d;
    Obj *obj = D_800DB634[car->id];
    u8 hit = 0;
    u8 air = 0;
    u8 flag = 1;
    s32 i;
    s32 t, k;

    for (i = 0; i < 4; i++) {
k = car->lim[i]; t = k; if (t < 0x51E) t = 0x51E; else t = car->lim[i]; if (car->load[i] >= -t) {
if (t) k = 0;
            flag = 0;
            i = 4;
        }
    }
    if (flag) {
        air = 1;
        flag = 0;
        for (i = 0; i < 4; i++) {
            if (car->w[i] >= 0 ? car->w[i] >= 0xD92 : -car->w[i] >= 0xD92) flag = 1;
        }
    }
    if (car->on) {
        if (flag) {
            flag = 0;
            for (i = 0; i < 4; i++) {
                if (isRough(car->surf[i] - 1)) {
                    flag = 1;
                    i = 4;
                }
            }
            if (flag && car->speed >= 0x4CCD) {
                math_scale_vector(&m.r[0], &car->vel, 0xFFFF0000);
                math_scale_vector(&d, &car->n, math_dot_product(&m.r[0], &car->n));
                m.r[0].x -= d.x;
                m.r[0].y -= d.y;
                m.r[0].z -= d.z;
                math_divide_vector(&m.r[0], &m.r[0], math_vector_length(&m.r[0]));
                math_cross_product(&m.r[2], &m.r[0], &car->n);
                math_divide_vector(&m.r[2], &m.r[2], math_vector_length(&m.r[2]));
                math_cross_product(&m.r[1], &m.r[2], &m.r[0]);
                math_divide_vector(&m.r[1], &m.r[1], math_vector_length(&m.r[1]));
                math_scale_vector(&m.r[1], &m.r[1], 0x8000);
                d.x = car->a.x - car->b.x;
                d.y = car->a.y - car->b.y;
                d.z = car->a.z - car->b.z;
                math_scale_vector(&d, &d, 0x8000);
                d.x += car->b.x;
                d.y += car->b.y;
                d.z += car->b.z;
                hit = 1;
                d.x -= car->c.x;
                d.y -= car->c.y;
                d.z -= car->c.z;
                gfx_spawn_impact_particles(car->speed, &d, car, &m, 0x1E0000, 0);
                obj->f22C += math_mul_fixed(car->speed > 0x10000 ? 0x10000 : car->speed, 0x28F);
                car_apply_damage_to_parts(car);
            }
            if (car->id < (u8)race_get_view_count() && (u32)(sys_get_clock_hundredths() - D_800DB5E4[car->id]) >= 0x1A) {
                if (car->speed > 0) {
                    if (car->speed > 0x10000) {
                        snd_play_body_scrape(car->id, 0x5C28, hit, car->id);
                    } else {
                        snd_play_body_scrape(car->id, math_mul_fixed(car->speed, 0x5C28), hit, car->id);
                    }
                    D_800DB5E4[car->id] = sys_get_clock_hundredths();
                }
            }
            pad_vibrate_on_impact(car, &car->vel, 0);
            math_scale_vector(&car->vel, &car->vel, 0xF851);
        } else if (air) {
            pad_vibrate_on_impact(car, &car->vel, 0);
        }
    }
}
