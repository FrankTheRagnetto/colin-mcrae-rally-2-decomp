/* ai_measure_road_ahead - Measures everything a computer driver looks at: speed, sliding, distance from the middle of the road, and the angle and speed compared with the road ahead and the ideal racing line. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct {
    u8 p0[0x2A4];
    Vec pos;
    Vec old;
    u8 p2BC[0x60];
    Vec dir;
    u8 p328[0x9C];
    Vec vel;
    u8 p3D0[0x35C];
    s32 speed;
    u8 p730[0xF4];
    s32 f824;
    u8 p828[0x288];
    s16 fAB0;
} Car;
typedef struct {
    s32 x0, x4, x8, xC, x10, x14, x18, x1C, x20[5], x34, x38, x3C[4], x4C, x50, cur, x58, x5C, x60, x64, x68[4], x78, x7C, x80;
} S;
typedef struct { s32 ang[370], spd[370], x[370], z[370]; } Line;
extern s16 D_80013140[];
extern Line *D_800E8338[];
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
s32 func_8003E284(s32);
s32 trk_get_total_route_points(void);
void trk_get_route_point_position(s32, Vec *);
s32 math_get_direction_angle(s32, s32);
#define WRAP(v) ((v) > 0xB3FFFF ? (v) - 0x1680000 : (v) < -0xB40000 ? (v) + 0x1680000 : (v))
#define SQ(v) math_mul_fixed(v, v)

static __inline__ s32 CosS(s16 a) { return D_80013140[a & 0xFFF] * 4; }
static __inline__ s32 CosU(u16 a) { return D_80013140[a & 0xFFF] * 4; }
static __inline__ s32 CosI(s32 a) { return D_80013140[a & 0xFFF] << 2; }
static __inline__ s32 MulCos(s32 d, s32 a) { a = a & 0xFFF; return math_mul_fixed(d, D_80013140[a] * 4); }
static __inline__ s32 Sin(s32 a) { s32 r; if (a < 0) r = D_80013140[a & 0xFFF]; else r = D_80013140[a & 0xFFF]; return r * 4; }
static __inline__ s32 Ang(s32 a) { return (a / 360 << 12) >> 16; }
static __inline__ s16 Ang2(s32 a) { return (a / 360 << 12) >> 16; }
static __inline__ s32 Deg(s32 v) { return (v / 360 << 12) >> 16; }
#define SET(d, e) v = e; if (v > 0xB3FFFF) d = v - 0x1680000; else { d = v; if (v < -0xB40000) d = v + 0x1680000; } v = 0
void ai_measure_road_ahead(Car *arg0, s32 arg1, S *arg2, s32 arg3) {
    s32 idx[20];
    Vec p;
    s32 x[20];
    s32 z[20];
    s32 ang[20];
    Vec d;
    s32 vang, dir, dist, lang, speed, cur, line;
    s32 i, n, len, prev, px, pz, head, v, u, k;
    s16 h16;

    n = arg2->cur;
    line = arg3;
    len = trk_get_total_route_points();
    idx[0] = n - 1;
    idx[1] = n;
    idx[4] = n + 2;
    idx[2] = n + 5;
    idx[3] = n + 2;
    for (i = 0; i < 5; i++) {
        if (idx[i] - len >= 0) {
            idx[i] = idx[i] - len;
        }
        if (idx[i] < 0) {
            idx[i] = len - 1;
        }
    }
    prev = 0;
    prev = idx[0];
    cur = idx[1];
    head = math_get_direction_angle(arg0->dir.z, arg0->dir.x);
    arg2->x10 = head;
    vang = math_get_direction_angle(arg0->vel.z, arg0->vel.x);
    pz = arg0->pos.z;
    px = arg0->pos.x;
    trk_get_route_point_position(idx[2], &p);
    z[2] = p.z;
    x[2] = p.x;
    if (arg1 & 1) {
        ang[2] = math_get_direction_angle(z[2] - pz, x[2] - px);
    }
    if (line) {
        ang[4] = math_get_direction_angle(D_800E8338[line]->z[idx[4]] - pz, D_800E8338[line]->x[idx[4]] - px);
    }
    if (arg1 & 2) {
        trk_get_route_point_position(idx[3], &p);
        z[3] = p.z;
        x[3] = p.x;
        ang[3] = math_get_direction_angle(z[3] - pz, x[3] - px);
    }
    speed = math_div_fixed(arg0->speed, 0x4000000) << 16;
    trk_get_route_point_position(cur, &p);
    z[1] = p.z;
    x[1] = p.x;
    trk_get_route_point_position(prev, &p);
    z[0] = p.z;
    x[0] = p.x;
    dir = math_get_direction_angle(z[1] - z[0], x[1] - x[0]);
    arg2->x4C = WRAP(dir);
    arg2->x50 = math_get_direction_angle(z[1] - pz, x[1] - px);
    dist = func_8003E284(SQ(px - x[1]) + SQ(pz - z[1])) << 2;
    if (line) {
        lang = math_get_direction_angle(D_800E8338[line]->z[cur] - D_800E8338[line]->z[prev], D_800E8338[line]->x[cur] - D_800E8338[line]->x[prev]);
    }
    {
        v = dir - math_get_direction_angle(z[2] - z[1], x[2] - x[1]);
        arg2->x5C = WRAP(v);
    }
    d.x = arg0->pos.x - arg0->old.x;
    d.y = arg0->pos.y - arg0->old.y;
    d.z = arg0->pos.z - arg0->old.z;
    for (i = 0; i < 32; i++) {
        if ((arg1 >> i) & 1) {
            switch (i) {
            case 0:
                SET(arg2->x18, head - ang[2]);
                break;
            case 1:
                SET(arg2->x1C, head - ang[3]);
                break;
            case 3:
                arg2->xC = arg0->f824;
                break;
            case 6:
                arg2->x0 = speed;
                break;
            case 8:
v = dir - arg2->x50; if (v > 0xB3FFFF) { u = ((v - 0x1680000) / 360 << 12) >> 16; } else if (!(v < -0xB40000)) { u = ((v) / 360 << 12) >> 16; } else { u = ((v + 0x1680000) / 360 << 12) >> 16; }
 arg2->x34 = math_mul_fixed(dist, D_80013140[u & 0xFFF] * 4);                break;
            case 9:
                SET(arg2->x38, head - dir);
                break;
            case 10:
                SET(arg2->x4, head - vang);
                break;
            case 11:
                arg2->x8 = arg0->fAB0;
                break;
            case 12:
                arg2->x60 = speed - D_800E8338[line]->spd[cur];
                break;
            case 14: {
                s32 t = D_800E8338[line]->ang[cur];
                v = D_800E8338[line]->spd[cur];
                if (v > 0x3C0000) {
                    if (speed >= 0x280000) {
                        s32 a = v - speed;
                        s32 r;
                        if (a > 0) {
 s32 b, c; c = math_mul_fixed(0xB333, v - 0x280000); b = v - 0x280000;
                            b -= c;
                            r = a - b;
                            if (r > 0) {
                                v = t - dir;
                                b = WRAP(v);
                                t -= math_mul_fixed(math_div_fixed(r, c), b);
                            }
                        }
                    } else {
                        t = dir;
                    }
                }
                SET(arg2->x64, head - t);
                break;
            }
            case 18:
                SET(arg2->x78, head - lang);
                break;
            case 20:
                SET(arg2->x80, head - ang[4]);
                break;
            }
        }
    }
}
