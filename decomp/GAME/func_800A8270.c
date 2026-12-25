/* gfx_spawn_wheel_debris - Throws loose bits up from each wheel of the first car above about 15 mph, choosing their kind and colour from the ground under the wheel and from the rally being driven. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { Vec r[3]; } Mat;
typedef struct { s32 m[3][3]; Vec t; } Frame;
#define SET(v, a, b, c) ((v)->x = (a), (v)->y = (b), (v)->z = (c))
typedef struct {
    u8 p0[0x2A4];
    Vec v2A4;
    u8 p2B0[0x138];
    Vec v3E8[4];
    u8 p418[0x264];
    Vec v67C;
    u8 p688[0xC];
    Vec v694;
    u8 p6A0[0x39A];
    s16 fA3A[4];
    u8 pA42[0x20];
    s16 fA62[4];
    u8 pA6A[0x9A];
    u8 fB04[4];
} Car;
typedef struct { u8 r, g, b; } Rgb;
extern Car *D_800DE5D0[];
typedef struct { Vec v[4]; } Four;
extern Vec D_800DECA4[][4];
#define WH(k) (D_800DECA4[arg0] + w)->k
s32 math_mul_fixed(s32, s32);
s32 math_vector_length(Vec *);
s32 track_get_rally(void);
s32 track_get_stage(void);
s32 rand(void);
s32 car_get_wheel_speed(Car *, u8, s32);
void gfx_spawn_debris_bit(s32, s32, Vec *, Vec *, s32, s32, Vec *, Vec *, s16 *, s32, s32, s32, Rgb *);
#define ABS(x) ((x) < 0 ? -(x) : (x))

static __inline__ s32 Level(s32 i) {
    if ((u8)gfx_get_falling_weather(i) == 1) return math_mul_fixed(gfx_get_rain_amount(i), 0xFF0000) >> 16;
    return 0;
}

void gfx_spawn_wheel_debris(s32 arg0) {
    Vec p;
    Vec e;
    Vec d;
    Rgb c;
    s32 w;
    s32 n = 0;
    u8 big;
    Car *car;

    if (arg0 > 0) return;
    car = D_800DE5D0[arg0];
    for (w = 0; w < 4; w++) {
        s32 k = car->fA62[w];
        u8 dirt, tar, snow, mud, any, a, b;
        big = 0;
        if (k == 0x19 || k == 0x2E || k == 0x2F || k == 0x30 || k == 0x31 || k == 0x32 || k == 0x4F || k == 0x32) big = 1;
        dirt = 0;
        if (k == 0x15 || k == 0x1D || k == 0x20 || k == 0x21 || k == 0x22 || k == 0x23 || k == 0x24 || k == 0x25 || k == 0x27 || k == 0x33 || k == 0x36 || k == 0x47 || k == 0x4F || k == 0x19) dirt = 1;
        tar = 0;
        if (k == 0x16 || k == 0x26 || k == 0x28 || k == 0x2C || k == 0x34 || k == 0x35 || k == 0x37 || k == 0x38) tar = 1;
        snow = 0;
        if (k == 0x17 || k == 0x29) snow = 1;
        mud = k == 0x18;
        any = 0;
        if (dirt || tar || snow || mud) any = 1;
        if (any) {
            switch ((u8)track_get_rally()) {
            case 0:
                if (dirt) { b = 0; a = 1; c.r = 0xEA; c.g = 0xDB; c.b = 0xFF; }
                else if (tar) { b = 1; a = 0; c.r = 0xF0; c.g = 0xF0; c.b = 0xF0; }
                break;
            case 1:
                b = 1;
                a = 0;
                if (dirt) {
                    if (!(u8)track_get_stage()) { c.r = 0; c.g = 0; c.b = 0; }
                    else { c.r = 0x99; c.g = 0xF0; c.b = 0xC3; }
                } else if (tar) { c.r = 0xF0; c.g = 0xDD; c.b = 0xF0; }
                break;
            case 2:
                b = 0; a = 1; c.r = 0x73; c.g = 0x74; c.b = 0xF0;
                break;
            case 4:
                if (dirt) { b = 0; a = 1; c.r = 0xE8; c.g = 0xF0; c.b = 0xF0; }
                else if (tar) { b = 1; a = 0; c.r = 0x9A; c.g = 0x8E; c.b = 0x20; }
                break;
            case 5:
                if (dirt) { b = 0; a = 1; c.r = 0xF0; c.g = 0xCA; c.b = 0xFB; }
                else if (tar) { b = 1; a = 0; c.r = 0xF0; c.g = 0xCA; c.b = 0; }
                break;
            case 6:
                if (dirt) { b = 0; a = 1; c.r = 0xF0; c.g = 0xF0; c.b = 0xF0; }
                else if (tar) { b = 1; a = 0; c.r = 0xF0; c.g = 0xF0; c.b = 0xF0; }
                else if (snow) { b = 0; a = 1; c.r = 0xEA; c.g = 0xDB; c.b = 0xF0; }
                break;
            case 7:
                if (dirt) { b = 0; a = 1; c.r = 1; c.g = 1; c.b = 0x67; }
                else if (tar) { b = 1; a = 0; c.r = 0xF0; c.g = 0xF0; c.b = 0xF0; }
                else if (snow) { b = 1; a = 0; c.r = 0xF0; c.g = 0xF0; c.b = 0; }
                else if (mud) { b = 0; a = 1; c.r = 1; c.g = 1; c.b = 0xF0; }
                break;
            default:
                b = 0; a = 1; c.r = 0xF0; c.g = 0xF0; c.b = 0xF0;
                break;
            }
        }
        if ((big || any) && car->fB04[w]) {
            s32 v, f, i;
            v = car_get_wheel_speed(car, 2, 0);
            v = ABS(v);
            if (v > 0xA0000) n = rand() % 4 / 4;
            if (v > 0xF0000) n = rand() % 3 / 2;
            v = math_vector_length(&car->v3E8[w]);
            v = ABS(v);
            d.x = 0;
            d.y = v;
            d.z = 0;
            d.y = car->v3E8[w].y;
            d.x = -car->v3E8[w].x / 4;
            d.z = -car->v3E8[w].z / 4;
            if (w == 0 || w == 2) f = -0x10000; else f = 0x10000;
            if (w != 2 && w != 3) f = math_mul_fixed(f, 0x3333);
            for (i = 0; i < n; i++) {
                    p.x = WH(x) - car->v2A4.x;
                    p.y = WH(y) - car->v2A4.y;
                    p.z = WH(z) - car->v2A4.z;
                    e.x = d.x;
                    e.y = d.y;
                    e.z = d.z;
                if (big) {
                    gfx_spawn_debris_bit(arg0, w, &p, &e, 0, f, &car->v694, &car->v67C, &car->fA3A[w], 0, 0, 0, &c);
                } else {
                    s32 cnt, j;
                    cnt = (0x100 - Level(arg0)) / 128 + 1;
                    if (a) {
                        for (j = 0; j < cnt; j++) {
                            gfx_spawn_debris_bit(arg0, w, &p, &e, 0, f, &car->v694, &car->v67C, &car->fA3A[w], 1, 0, 0, &c);
                        }
                    }
                    if (b) {
                        for (j = 0; j < cnt; j++) {
                            gfx_spawn_debris_bit(arg0, w, &p, &e, 0, f, &car->v694, &car->v67C, &car->fA3A[w], 1, 1, 0, &c);
                        }
                    }
                }
            }
        }
    }
}
