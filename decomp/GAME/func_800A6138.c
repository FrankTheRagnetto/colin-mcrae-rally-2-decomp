/* gfx_spawn_wheel_dust_and_snow - Throws up dust or snow from the first car's wheels, coloured to suit the country and the ground; rain stops the dust. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { u8 r, g, b, a; } Rgb;
typedef struct { u8 kind; u8 pad[7]; } Slot;
typedef struct { s32 x0; Slot *slot; } Setup;
typedef struct {
    u8 p0[0x2A4];
    Vec v2A4;
    u8 p2B0[0x138];
    Vec v3E8[4];
    u8 p418[0x258];
    Vec v670;
    Vec v67C;
    Vec v688;
    Vec v694;
    u8 p6A0[0x184];
    s32 f824[4];
    s32 f834[4];
    u8 p844[0x206];
    s16 fA4A[4];
    u8 pA52[0x10];
    s16 fA62[4];
    u8 pA6A[0x54];
    s8 fABE;
    u8 pABF[0x45];
    u8 fB04[4];
} Car;
extern Rgb D_8005B790;
extern Car *D_800DE5D0[];
extern Vec D_800DECA4[][4];
extern Vec D_800DECBC[][4];
extern Vec D_800DECD4[][4];
extern u8 D_800DED24[][4];
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
void math_scale_vector(Vec *, Vec *, s32);
s32 track_get_rally(void);
s32 race_get_view_count(void);
s32 rand(void);
void gfx_spawn_particle(s32, Vec *, Vec *, s32, s32, Rgb *, s32, s32 *);
u8 replay_is_playing(u8);
Setup *race_get_state_table(void);
s32 car_get_wheel_speed(Car *, u8, s32);
void car_add_tyre_dirt(s32, s32, s32, s32);
s32 car_get_wheel_slide(s32, s32);
u8 gfx_get_falling_weather(s32);
s32 gfx_get_rain_amount(s32);
#define ABS(x) ((x) < 0 ? -(x) : (x))

static __inline__ s32 RND(void) {
    return (rand() & 0x7FFF) * 2;
}
static __inline__ s32 Level1(s32 i) {
    if (gfx_get_falling_weather(i) == 1) return math_mul_fixed(gfx_get_rain_amount(i), 0xFF0000) >> 16;
    return 0;
}
static __inline__ s32 Level2(s32 i) {
    if (gfx_get_falling_weather(i) == 2) return math_mul_fixed(gfx_get_rain_amount(i), 0xFF0000) >> 16;
    return 0;
}


void gfx_spawn_wheel_dust_and_snow(s32 arg0) {
    Rgb c = D_8005B790;
    Vec pos, a, p, q, b, sum, d, e, o, v, f, g, h;
    s32 w, emit, n, other, lim, kind, m, k, r, t, i;
    u8 big, rear, spec, one, s1, s2, s3, s4, any, snow;
    Car *car;

    if (arg0 > 0) return;
    car = D_800DE5D0[arg0];
    for (w = 0; w < 4; w++) {
        emit = 0;
        big = 0;
        other = w ^ 1;
        rear = w == 2 || w == 3;
        spec = car->fABE == 7;
        if ((spec && rear) || (!spec && !rear)) big = 1;
        m = car->fA4A[w];
        k = car->fA62[w];
        s4 = 0;
        if (m == 0xB || k == 0x5B || k == 0x5C || k == 0x5D) s4 = 1;
        s3 = 0;
        if (m == 0xA || m == 6 || k == 0x1B || k == 0x1C || k == 0x11 || k == 0x12 || k == 0x48) s3 = 1;
        s1 = m == 9;
        s2 = 0;
        if (m == 0xD || m == 0x18) s2 = 1;
        if (s2 && car_get_wheel_slide(arg0, w) < 0xE666) s2 = 0;
        if (s1 && RND() >= 0x3334) s1 = 0;
        if (s3 && RND() > 0x6666) s3 = 0;
        if (s4 && RND() > 0x8000) s4 = 0;
        track_get_rally();
        if (!(u8)track_get_rally()) s1 = s3 = s4 = 0;
        any = 0;
        if (s4 || s3 || s1 || s2) any = 1;
        if (Level1(arg0) >= 2) any = 0;
        if (any && ABS(car_get_wheel_speed(car, 0, 0)) > 0x1E0000 && arg0 < (u8)race_get_view_count()) car_add_tyre_dirt(arg0, w, 1, 0);
        if (big) any = 0;
        if (any) {
            u8 mud, tar, dirt;
            c.r = 0xEB;
            c.g = 0xB8;
            c.b = 0xA0;
            dirt = 0;
            if (k == 2 || k == 3 || k == 4 || k == 5 || k == 0x11 || k == 0x1B || k == 0x5D) dirt = 1;
            tar = 0;
            if (k == 8 || k == 9 || k == 0xA || k == 0x12 || k == 0x1C || k == 0x5B) tar = 1;
            mud = 0;
            if (k == 6 || k == 0xA) mud = 1;
            switch ((u8)track_get_rally()) {
            case 7:
                any = 0;
                break;
            case 4:
                c.r = 0xF0; c.g = 0xD1; c.b = 0;
                break;
            case 5:
                if (mud) { c.r = 0xBC; c.g = 0x56; c.b = 0x14; }
                else if (tar) { c.r = 0x6C; c.g = 0x4B; c.b = 0; }
                else { c.r = 0xF0; c.g = 0x9F; c.b = 0x12; }
                break;
            case 0:
                c.r = 0x90; c.g = 0x7F; c.b = 0x78;
                break;
            case 1:
                if (dirt) { c.r = 0xEB; c.g = 0xB8; c.b = 0xA0; break; }
            default:
                c.r = 0xF0; c.g = 0xF0; c.b = 0xF0;
                break;
            }
        }
        snow = 0;
        if (m == 0x11 || m == 0x13 || m == 0x14 || m == 0x15 || m == 0x16 || m == 0x17) snow = 1;
        {
            u8 deep = m == 0x13 || m == 0x14 || m == 0x15;
            if (big && !deep) snow = 0;
        }
        if (snow) { c.r = 0xFF; c.g = 0xFF; c.b = 0xFF; }
        if (big && replay_is_playing(arg0)) snow = 0;
        if (snow && big && Level2(arg0) >= 0x65) snow = 0;
        if (any || snow) emit = 1;
        if (!car->fB04[w]) emit = 0;
        kind = 4;
        lim = 0x230000;
        if (big) lim = 0x320000;
        r = ABS(car_get_wheel_speed(car, 0, 0));
        if (r < 0x1E0000) {
            r = math_div_fixed(r, 0x1E0000);
            if (r < RND()) emit = 0;
        }
        if (big) {
            kind = 6;
            if (!replay_is_playing(arg0) && RND() > 0xB333) emit = 0;
        }
        if (arg0 > 0 && RND() > 0x8000) emit = 0;
        if (emit) {
            if (kind == 4) n = rand() % 1 + 1;
            else n = 1;
            d.x = (D_800DECA4[arg0] + w)->x - (D_800DECD4[arg0] + w)->x;
            d.y = (D_800DECA4[arg0] + w)->y - (D_800DECD4[arg0] + w)->y;
            d.z = (D_800DECA4[arg0] + w)->z - (D_800DECD4[arg0] + w)->z;
            r = ABS(car->f834[w]) - 0xCCC;
            t = ABS(car->f824[w]) - 0xCCC;
            pos.x = (car->v3E8 + w)->x;
            pos.y = (car->v3E8 + w)->y;
            pos.z = (car->v3E8 + w)->z;
            if (rear) {
                math_scale_vector(&a, &car->v67C, car->f824[w]);
                math_scale_vector(&b, &car->v694, RND() - 0x8000);
            } else {
                math_scale_vector(&a, &car->v670, car->f824[w]);
                math_scale_vector(&b, &car->v688, RND() - 0x8000);
            }
            if (kind == 5) {
                math_scale_vector(&b, &b, 0x1999);
                one = 1;
            } else {
                math_scale_vector(&b, &b, 0x4CCC);
                one = 0;
            }
            if (!big) one = 1;
            math_scale_vector(&a, &a, 0x1999);
            sum.x = pos.x + a.x;
            sum.y = pos.y + a.y;
            sum.z = pos.z + a.z;
            sum.x += b.x;
            sum.y += b.y;
            sum.z += b.z;
            if (r > 0 || t > 0) {
                r = math_div_fixed(r, 0x20000);
                t = math_div_fixed(t, 0x8000);
                if (r < 0) r = 0; if (t < 0) t = 0;
            }
            if (replay_is_playing(arg0) || race_get_state_table()->slot[arg0].kind == 7) {
                kind = 7;
                one = 1;
            }
            if (any) kind += 4;
            for (i = 0; i < n; i++) {
                math_scale_vector(&e, &d, -RND());
                if (!big) {
                    r = RND();
                    if (!one) r = math_div_fixed(r, RND() * 9 + 0x1547A);
                    math_scale_vector(&p, &D_800DECA4[arg0][other], r);
                    math_scale_vector(&q, &D_800DECA4[arg0][w], 0x10000 - r);
                } else {
                    r = RND();
                    if (!one) {
                        r = math_div_fixed(r, RND() * 9 + 0x1547A);
                        r = math_div_fixed(r, RND() * 14 + 0x30000);
                    }
                    math_scale_vector(&p, &D_800DECA4[arg0][other], r);
                    math_scale_vector(&q, &D_800DECA4[arg0][w], 0x10000 - r);
                }
                p.x += q.x;
                p.y += q.y;
                p.z += q.z;
                if (kind == 6 || kind == 0xA || kind == 4 || kind == 8) {
                    o.x = p.x - car->v2A4.x;
                    o.y = p.y - car->v2A4.y;
                    o.z = p.z - car->v2A4.z;
                    o.x += e.x;
                    o.y += e.y;
                    o.z += e.z;
                    if (kind != 4 && kind != 8 && !spec && (w == 2 || w == 3)) {
                        f.x = D_800DECBC[arg0][0].x - D_800DECA4[arg0][0].x;
                        f.y = D_800DECBC[arg0][0].y - D_800DECA4[arg0][0].y;
                        f.z = D_800DECBC[arg0][0].z - D_800DECA4[arg0][0].z;
                        math_scale_vector(&f, &f, 0x6666);
                        o.x += f.x;
                        o.y += f.y;
                        o.z += f.z;
                    }
                    v.y = car->v3E8[w].y / 10;
                    v.x = -car->v3E8[w].x / 4;
                    v.z = -car->v3E8[w].z / 4;
                    r = ABS(car_get_wheel_speed(car, 2, 0));
                    if (lim < r) {
                        r = math_div_fixed(lim, r);
                        v.x = math_mul_fixed(v.x, r);
                        v.y = math_mul_fixed(v.y, r);
                        v.z = math_mul_fixed(v.z, r);
                    } else {
                        g.x = sum.x - (car->v3E8 + w)->x;
                        g.y = sum.y - (car->v3E8 + w)->y;
                        g.z = sum.z - (car->v3E8 + w)->z;
                        math_scale_vector(&g, &g, 0x6666);
                        v.x += g.x;
                        v.y += g.y;
                        v.z += g.z;
                    }
                    gfx_spawn_particle(kind, &o, &v, o.y - 0x10000, 0, &c, D_800DED24[arg0][w], &arg0);
                } else {
                    sum.x = 0;
                    sum.y = 0;
                    sum.z = 0;
                    r = RND();
                    if (!one) r = math_div_fixed(r, RND() * 9 + 0x1547A);
                    math_scale_vector(&p, &D_800DECA4[arg0][other], r);
                    math_scale_vector(&q, &D_800DECA4[arg0][w], 0x10000 - r);
                    p.x += q.x;
                    p.y += q.y;
                    p.z += q.z;
                    h.x = p.x + e.x;
                    h.y = p.y + e.y;
                    h.z = p.z + e.z;
                    gfx_spawn_particle(kind, &h, &car->v3E8[w], p.y - 0x10000, 0, &c, D_800DED24[arg0][w], &arg0);
                }
            }
        }
    }
}
