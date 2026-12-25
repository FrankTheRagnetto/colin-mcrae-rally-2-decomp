/* car_swing_loose_bumper - Moves the loose rear bumper: it rattles, then hangs from one end and swings with the car's jolts and the road, scrapes, and is finally torn off. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { s16 x, y, z, pad; } SVec;
typedef struct { Vec r[3]; } Mat;
typedef struct {
    s32 unk0;
    Mat *out;
    s32 unk8;
    u8 padC[0x10];
    Vec a;             /* 0x1C */
    Vec b;             /* 0x28 */
    u8 pad34[0xC];
    Vec v40;
    u32 flags;
    u8 pad50[4];
    s16 ang;
    s16 unk56;
    s32 unk58;
    u8 pad5C[4];
    Vec vel;           /* 0x60 */
    Vec in;            /* 0x6C */
    Mat m;             /* 0x78 */
} Door;
typedef struct {
    u8 pad0[0x31C];
    Vec v31C;
    u8 pad328[0x9C];
    Vec v3C4;
    Vec v3D0;
    u8 pad3DC[0x6C];
    Vec v448;
    u8 pad454[0x2B8];
    s32 unk70C;
    u8 pad710[0x1C];
    s32 unk72C;
    u8 pad730[0x38B];
    s8 unkABB;
    u8 padABC[0x48];
    u8 unkB04[4];
} Car;
extern s16 D_80013140[];
extern s32 D_800D6EC0;
extern s16 D_800DA53C;
extern Car *D_800DA540;
extern Door *D_800DA548;
s32 math_vector_length(Vec *);
void car_drop_bumper_side(void);
void math_divide_vector(Vec *, Vec *, s32);
void math_scale_vector(Vec *, Vec *, s32);
s32 math_mul_fixed(s32, s32);
s32 math_reciprocal_fixed(s32);
s32 math_dot_product(Vec *, Vec *);
void car_scrape_bumper_sparks(Vec *, s32);
void math_rotate_vector_inverse(Vec *, Vec *, s32);
void math_cross_product(Vec *, Vec *, Vec *);
void math_rotate_axes(Mat *, SVec *);
void math_set_matrix_x_axis(Vec *, Mat *);
void math_set_matrix_y_axis(Vec *, Mat *);
void math_set_matrix_z_axis(Vec *, Mat *);
void car_place_loose_panel(void);
void car_throw_off_panel(Vec *);
#define SIN(a) (D_80013140[(a) & 0xFFF] * 4)
#define COS(a) (D_80013140[((a) + 0x400) & 0xFFF] * 4)
#define ABS(x) ((x) < 0 ? -(x) : (x))
#define SET(v, a, b, c) (v).x = a; (v).y = b; (v).z = c
#define ADD(d, a) (d).x += (a).x; (d).y += (a).y; (d).z += (a).z
#define SUB(d, a, b) (d).x = (a).x - (b).x; (d).y = (a).y - (b).y; (d).z = (a).z - (b).z
#define DEG(x) (((x) / 360) >> 4)

static inline u8 Broken(void) {
    if (math_vector_length(&D_800DA548->v40) > D_800DA548->unk58 + D_800DA540->unk70C) {
        D_800DA548->flags &= ~1;
        car_lose_body_part(D_800DA540, (D_800DA548->flags >> 4) & 0xF);
        return 1;
    }
    return 0;
}

static inline void Apply(Mat *t, SVec *rot) {
    if (D_800DA540->unk72C >= 0x7AF) {
        math_rotate_axes(t, rot);
    }
    math_set_matrix_x_axis(&t->r[0], D_800DA548->out);
    math_set_matrix_y_axis(&t->r[1], D_800DA548->out);
    math_set_matrix_z_axis(&t->r[2], D_800DA548->out);
}

void car_swing_loose_bumper(void) {
    Vec f;
    Vec tq;
    Vec w;
    Vec acc;
    Vec sp;
    Vec n;
    Vec hitv;
    Vec step;
    Vec vel;
    Vec air;
    SVec rot;
    Mat t;
    u8 hit;
    u8 idx;
    u8 out;
    u8 fix;
    s32 len;
    s32 dot;
    s32 sgn;
    s32 k;
    s32 e;
    u32 fl;
    s32 a;

    if (Broken()) {
        return;
    }
    switch (D_800DA540->unkABB) {
    default:
        if (!(D_800DA548->flags & 6)) {
            car_drop_bumper_side();
        }
        hit = 0;
        SET(acc, 0, 0, 0);
        SET(f, 0, 0, 0);
        if (D_800DA548->flags & 2) {
            SET(n, SIN(D_800DA548->ang), 0, COS(D_800DA548->ang));
            SET(sp, 0, 0, 0);
            if (D_800DA548->a.z > 0) {
                SUB(w, n, D_800DA548->m.r[2]);
            } else {
                SUB(w, D_800DA548->m.r[2], n);
            }
            len = math_vector_length(&w);
            if (len > 0) {
                math_divide_vector(&w, &w, len);
                math_scale_vector(&sp, &w, -math_mul_fixed(len, 0x40000));
            }
            SUB(vel, D_800DA540->v3C4, D_800DA540->v3D0);
            SET(air, 0, 0, 0);
            k = D_800DA548->a.z > 0 ? 1 : 0;
            idx = ((D_800DA548->flags & 0xF0) == 0x10) ? k | 2 : k;
            len = idx; if (idx & 1) idx = 0;
            if (D_800DA540->unkB04[len] != 0) {
                math_scale_vector(&air, &D_800DA540->v448, math_dot_product(&D_800DA540->v3C4, &D_800DA540->v448));
                SUB(air, D_800DA540->v3C4, air);
                math_scale_vector(&air, &air, 0x3333);
                car_scrape_bumper_sparks(&air, len);
            }
            w.x = air.x + vel.x;
            w.y = air.y + vel.y;
            w.z = air.z + vel.z;
            len = math_vector_length(&w);
            if (len > 0x4CCC) {
                dot = math_dot_product(&w, &D_800DA540->v31C);
                if ((D_800DA548->flags & 0xF0) == 0x10) {
if (D_800DA548->a.z < 0) { sgn = -0x10000; out = 1; } else { sgn = 0x10000; out = 0; }
                } else {
if (D_800DA548->a.z < 0) { sgn = -0x10000; out = 0; } else { sgn = 0x10000; out = 1; }
                }
                if (dot < 0) {
                    sgn = math_mul_fixed(sgn, -0x10000);
                    dot = -dot;
                }
                if (dot > 0x4CCC) {
                    dot -= 0x4CCC;
                    dot = math_mul_fixed(dot, math_reciprocal_fixed(0x4CCC));
                    if (dot > 0x10000) {
                        dot = 0x10000;
                    }
                    dot = math_mul_fixed(math_mul_fixed(dot, 0x50000), sgn) + D_800DA548->ang * 5760;
                    D_800DA548->ang = DEG(dot);
                    if (out ? D_800DA548->ang > 0 : D_800DA548->ang < 0) {
                        D_800DA548->ang = 0;
                    }
                    if (ABS(D_800DA548->ang) >= 0xE4) {
                        hit = 1;
                    }
                }
                math_divide_vector(&w, &w, len);
                math_scale_vector(&w, &w, 0x4CCC);
            }
            if (!hit) {
                math_scale_vector(&vel, &vel, -0xA0000);
                ADD(f, vel);
                math_scale_vector(&air, &air, -0x40000);
                ADD(f, air);
                f.y -= 0x4000;
            } else {
                math_scale_vector(&vel, &vel, -0xA0000);
                ADD(f, vel);
                math_scale_vector(&air, &air, -0x140000);
                ADD(f, air);
                hitv = f;
            }
            k = 0x10000 - D_800D6EC0;
            if (k < 0) {
                k = 0;
            } else if (k > 0x8000) {
                k = 0x8000;
            }
            math_scale_vector(&D_800DA548->vel, &D_800DA548->vel, math_mul_fixed(k, 0xC937) + 0x8000);
            math_rotate_vector_inverse(&w, &f, D_800DA548->unk8);
            f = w;
            if (!hit) {
                ADD(f, sp);
            } else {
                SET(D_800DA548->vel, 0, 0, 0);
            }
            SUB(w, D_800DA548->b, D_800DA548->a);
            math_cross_product(&tq, &f, &w);
            if (!hit) {
                tq.z = 0;
            }
            acc.x = -math_mul_fixed(tq.x, D_800DA548->in.x);
            acc.y = -math_mul_fixed(tq.y, D_800DA548->in.y);
            acc.z = -math_mul_fixed(tq.z, D_800DA548->in.z);
            math_scale_vector(&acc, &acc, D_800D6EC0);
            ADD(D_800DA548->vel, acc);
        }
        if (D_800DA548->flags & 6) {
            D_800DA548->flags |= 8;
            if (!hit && !(D_800DA548->flags & 4) && D_800DA540->unk72C < 0x7AF) {
                D_800DA548->flags &= ~8;
            }
            if ((D_800DA548->flags & 0xA) != 2) {
                math_scale_vector(&step, &D_800DA548->vel, D_800D6EC0);
                math_scale_vector(&acc, &acc, D_800D6EC0 / 2);
                SUB(step, step, acc);
                rot.x = math_mul_fixed(step.x, 0x28B);
                rot.y = math_mul_fixed(step.y, 0x28B);
                rot.z = math_mul_fixed(step.z, 0x28B);
                math_rotate_axes(&D_800DA548->m, &rot);
            } else {
                SET(D_800DA548->vel, 0, 0, 0);
            }
        }
        if ((D_800DA548->flags & 0xA) == 0xA && !hit) {
            fix = 0;
#define STOPX(op) if (D_800DA548->m.r[2].x op 0) { fix = 1; D_800DA548->m.r[2].x = 0; D_800DA548->vel.x = 0; }
#define STOPY(op) if (D_800DA548->m.r[2].y op 0) { fix = 1; D_800DA548->m.r[2].y = 0; D_800DA548->vel.y = 0; }
            if ((D_800DA548->flags & 0xF0) == 0x10) {
                if (D_800DA548->a.z > 0) {
                    STOPX(<);
                    STOPY(<);
                } else {
                    STOPX(>);
                    STOPY(>);
                }
            } else {
                if (D_800DA548->a.z > 0) {
                    STOPX(>);
                    STOPY(<);
                } else {
                    STOPX(<);
                    STOPY(>);
                }
            }
            if (fix) {
                math_divide_vector(&D_800DA548->m.r[2], &D_800DA548->m.r[2], math_vector_length(&D_800DA548->m.r[2]));
                D_800DA548->m.r[1].x = 0;
            }
            math_scale_vector(&w, &D_800DA548->m.r[2], math_dot_product(&D_800DA548->m.r[2], &D_800DA548->m.r[1]));
            SUB(w, D_800DA548->m.r[1], w);
            math_divide_vector(&D_800DA548->m.r[1], &w, math_vector_length(&w));
            math_cross_product(&w, &D_800DA548->m.r[1], &D_800DA548->m.r[2]);
            math_divide_vector(&D_800DA548->m.r[0], &w, math_vector_length(&w));
        }
        if (!(D_800DA548->flags & 4)) {
            SET(rot, 0, 0, 0);
            if (!(D_800DA548->flags & 2)) {
                a = DEG(math_mul_fixed(D_800DA53C * 5760, 0x10000));
                if ((D_800DA548->flags & 0xF0) == 0x10) {
                    rot.z = a;
                } else {
                    rot.z = -a;
                }
            } else {
                a = DEG(math_mul_fixed(D_800DA53C * 5760, 0x8000));
                if ((D_800DA548->flags & 0xF0) == 0x10) {
                    if (D_800DA548->a.z > 0) {
                        rot.x = -a;
                        rot.y = a;
                    } else {
                        rot.x = a;
                        rot.y = -a;
                    }
                } else {
                    if (D_800DA548->a.z > 0) {
                        rot.x = -a;
                        rot.y = -a;
                    } else {
                        rot.x = a;
                        rot.y = a;
                    }
                }
            }
            t = D_800DA548->m;
            Apply(&t, &rot);
        } else {
            math_set_matrix_x_axis(&D_800DA548->m.r[0], D_800DA548->out);
            math_set_matrix_y_axis(&D_800DA548->m.r[1], D_800DA548->out);
            math_set_matrix_z_axis(&D_800DA548->m.r[2], D_800DA548->out);
        }
        break;
    case 9:
        hit = 0;
        rot.x = 0;
        rot.y = -DEG(math_mul_fixed(D_800DA53C * 5760, 0x10000));
        rot.z = 0;
        t = D_800DA548->m;
        Apply(&t, &rot);
        break;
    case 11:
        hit = 0;
        rot.x = 0;
        rot.y = -DEG(math_mul_fixed(D_800DA53C * 5760, 0x20000));
        rot.z = 0;
        t = D_800DA548->m;
        Apply(&t, &rot);
        break;
    }
    car_place_loose_panel();
    if (hit) {
        car_throw_off_panel(&hitv);
    }
}
