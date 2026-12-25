/* gfx_move_precipitation - Moves the rain drops or snowflakes of one view with gravity, wind and camera movement, wraps them round so they never run out, and fades the rain on two fixed stretches of road. */
typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { u8 m[0x44]; s32 x44; u8 pad[0xC]; } Cam;
typedef struct {
    s32 x0, x4; V pos, old, rel, vel, side, neg;
    s32 inv, x54, x58, x5C, x60, x64, x68, x6C, x70; s16 n, first; u8 x78; u8 pad79[3];
} Snow;
typedef struct { V p; s32 xC, x10, x14, x18; u8 x1C, x1D, x1E, x1F; } Flake;
typedef struct { u8 pad0[0x2A4]; V pos; u8 pad2B0[0x6C]; V dir; } Car;
typedef struct { V dir; s32 w, s; } Wind;
extern s32 D_800D7288;
extern s32 D_800D728C;
extern Cam D_800DACE4[];
extern Cam D_800DACEC[];
extern Car *D_800DE5D0[];
extern Wind D_800E3CB0;
extern s32 D_800E3D34;
extern Flake D_800E3D54[];
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
s32 math_reciprocal_fixed(s32);
void math_divide_vector(V *, V *, s32);
u8 track_is_night(void);
u8 track_get_rally(void);
u8 track_get_stage(void);
void math_get_matrix_position(V *, Cam *);
void math_get_matrix_z_axis(V *, Cam *);
s32 func_8003E284(s32);
#define MUL(d, a, k) (d).x = math_mul_fixed((a).x, k); (d).y = math_mul_fixed((a).y, k); (d).z = math_mul_fixed((a).z, k)
#define ADD(d, a, b) (d).x = (a).x + (b).x; (d).y = (a).y + (b).y; (d).z = (a).z + (b).z
#define SUB(d, a, b) (d).x = (a).x - (b).x; (d).y = (a).y - (b).y; (d).z = (a).z - (b).z

void gfx_move_precipitation(u8 arg0, Snow *s, s32 arg2) {
    V pos, vel, d, dv, step, side, t;
    s32 i, k, k2;
    Car *c;
    Flake *f;

    k2 = 0;
    k = math_mul_fixed(s->x58, D_800E3D34);
    if (k > 0x10000) {
        k = 0x10000;
    }
    MUL(s->vel, D_800E3CB0.dir, math_mul_fixed(k, D_800E3CB0.s));
    if (s->x0 == 1) {
        s->vel.y = -(math_mul_fixed(0xCCCD, k) + 0x13333);
    } else {
        s->vel.y = -(math_mul_fixed(0x3333, k) + 0x1999);
    }
    s->x78 = 0;
    if (track_get_rally() == 6 && track_get_stage() == 0 && (u32)(s->x6C - 0x67) < 6) {
        s->x78 = 1;
    }
    if (track_get_rally() == 7 && track_get_stage() == 2 && (u32)(s->x6C - 0x1D6) < 2) {
        s->x78 = 1;
    }
    if (s->x78) {
        s->x64 -= math_mul_fixed(0x3333, D_800D7288);
        if (s->x64 < 0) {
            s->x64 = 0;
        }
    } else {
        s->x64 += math_mul_fixed(0x3333, D_800D7288);
        if (s->x64 > 0x10000) {
            s->x64 = 0x10000;
        }
    }
    if (!track_is_night()) {
        math_get_matrix_position(&pos, &D_800DACEC[arg2]);
        math_get_matrix_z_axis(&vel, &D_800DACEC[arg2]);
    } else {
        c = D_800DE5D0[arg2];
        pos = c->pos;
        vel = c->dir;
    }
    if (s->x0 == 2) {
        s->side.x = vel.z;
        s->side.y = 0;
        s->side.z = -vel.x;
        math_divide_vector(&s->side, &s->side, func_8003E284(math_mul_fixed(s->side.x, s->side.x) + math_mul_fixed(s->side.y, s->side.y) + math_mul_fixed(s->side.z, s->side.z)) << 2);
        side.x = D_800E3CB0.dir.z;
        side.y = 0;
        side.z = -D_800E3CB0.dir.x;
        MUL(side, side, math_mul_fixed(D_800E3CB0.s, 0x8000));
    }
    if (!track_is_night()) {
        MUL(vel, vel, 0xA0000);
    } else {
        MUL(vel, vel, 0xE0000);
    }
    ADD(pos, pos, vel);
    if (!track_is_night()) {
        SUB(dv, pos, s->old);
        dv.y = 0;
        MUL(dv, dv, D_800D728C);
        SUB(s->rel, s->vel, dv);
        s->old = pos;
        MUL(t, vel, math_mul_fixed(math_div_fixed(D_800DACE4[arg2].x44, 0xB333) - 0x10000, 0x4CCC));
        ADD(pos, pos, t);
    } else {
        s->old = pos;
    }
    s->pos = pos;
    MUL(step, s->vel, D_800D7288);
    MUL(s->neg, step, -0x10000);
    if (s->neg.y != 0) {
        s->inv = math_reciprocal_fixed(s->neg.y);
    } else {
        s->inv = 0;
    }
    if (s->x0 == 2) {
        k2 = math_mul_fixed(s->x58, D_800E3D34);
        if (k2 > 0x10000) {
            k2 = 0x10000;
        }
        k2 = math_mul_fixed(k2, D_800D7288);
    }
    for (i = 0; i < s->n; i++) {
        f = &D_800E3D54[s->first + i];
        ADD(f->p, f->p, step);
        if (s->x0 == 2) {
            MUL(t, side, math_mul_fixed(k2, f->x18));
            ADD(f->p, f->p, t);
        }
        SUB(d, f->p, s->pos);
        f->x1E = 0;
        if (d.x > 0) {
            while (d.x > 0) d.x -= 0x60000;
        } else if (d.x < -0x60000) {
            while (d.x < -0x60000) d.x += 0x60000;
        }
        if (d.y > 0x60000) {
            while (d.y > 0x60000) d.y -= 0xC0000;
        } else if (d.y < -0x60000) {
            while (d.y < -0x60000) d.y += 0xC0000;
            f->x1E = 1;
        }
        if (d.z > 0) {
            while (d.z > 0) d.z -= 0x60000;
        } else if (d.z < -0x60000) {
            while (d.z < -0x60000) d.z += 0x60000;
        }
        ADD(f->p, d, s->pos);
        if (s->x0 == 2) {
            f->x14 += math_mul_fixed(f->xC, D_800D7288);
            if (f->x14 > 0x1680000) {
                f->x14 -= 0x1680000;
            }
        }
    }
    if (arg0 && s->x5C != s->x58) {
        if (s->x5C > s->x58) {
            s->x58 += math_mul_fixed(s->x60, D_800D7288);
            if (s->x58 > s->x5C) {
                s->x58 = s->x5C;
            }
        } else if (s->x5C < s->x58) {
            s->x58 -= math_mul_fixed(s->x60, D_800D7288);
            if (s->x58 < s->x5C) {
                s->x58 = s->x5C;
            }
        }
    }
}
