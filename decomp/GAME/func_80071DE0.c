/* car_swing_loose_rear_part - Moves a small loose part at the rear that hangs from one side: it swings with the car's jolts, stops against the body, and flies off on a hard knock once badly damaged. (a best reading, not sure) */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { Vec a, b, c; } Tri;
typedef struct { s16 x, y, z; } SVec;
typedef struct {
    s32 unk0; void *unk4; void *unk8; u8 padC[0x10]; Vec unk1C; Vec unk28; u8 pad34[0xC]; Vec unk40; u32 flags; s32 unk50; s16 unk54; s32 unk58; s32 unk5C;
    Vec unk60; Vec unk6C; Tri unk78;
} Obj;
typedef struct {
    u8 p0[0x3C4]; Vec x3C4; Vec x3D0; u8 p3DC[0x330]; s32 x70C; u8 p710[0x1C]; s32 x72C; u8 p730[0x38A]; s8 xABA, xABB;
} Car;
typedef struct { u8 p0[0x288]; s32 x288; } Ctl;
extern s16 D_80013140[];
extern s32 D_800D6EC0;
extern Vec *D_800DA4A4[];
extern s16 D_800DA53C;
extern Car *D_800DA540;
extern Ctl *D_800DA544;
extern Obj *D_800DA548;
s32 math_mul_fixed(s32, s32);
void math_rotate_vector_inverse(Vec *, Vec *, void *);
void math_cross_product(Vec *, Vec *, Vec *);
void math_scale_vector(Vec *, Vec *, s32);
void math_divide_vector(Vec *, Vec *, s32);
s32 math_dot_product(Vec *, Vec *);
s32 math_vector_length(Vec *);
void math_set_matrix_x_axis(void *, void *);
void math_set_matrix_z_axis(void *, void *);
void math_set_matrix_y_axis(void *, void *);
void car_throw_off_panel(Vec *);
void car_place_loose_panel(void);
void math_rotate_axes(void *, SVec *);
#define SIN(a) (D_80013140[(a) & 0xFFF] * 4)
#define COS(a) (D_80013140[((a) + 0x400) & 0xFFF] * 4)
#define ADD(d, a, b) d.x = a.x + b.x; d.y = a.y + b.y; d.z = a.z + b.z
#define SUB(d, a, b) d.x = a.x - b.x; d.y = a.y - b.y; d.z = a.z - b.z
#define SET(d, a, b, c) d.x = a; d.y = b; d.z = c

static inline u8 broke(void) {
    if (math_vector_length(&D_800DA548->unk40) > D_800DA548->unk58 + D_800DA540->x70C) {
        D_800DA548->flags &= ~1;
        car_lose_body_part(D_800DA540, (D_800DA548->flags >> 4) & 0xF);
        return 1;
    }
    return 0;
}

static inline void put(SVec *rot) {
    Tri t;

    t = D_800DA548->unk78;
    if (D_800DA540->x72C >= 0x7AF) {
        math_rotate_axes(&t, rot);
    }
    math_set_matrix_x_axis(&t.a, D_800DA548->unk4);
    math_set_matrix_y_axis(&t.b, D_800DA548->unk4);
    math_set_matrix_z_axis(&t.c, D_800DA548->unk4);
}

void car_swing_loose_rear_part(void) {
    SVec rot;
    Vec d, v, push, f, m, w, r, hitv;
    u8 hit;
    s32 n, k;

    if (D_800DA540->xABB != 8) {
        if (broke()) {
            return;
        }
        hit = 0;
        if (!(D_800DA548->flags & 4)) {
            v.x = SIN(D_800DA548->unk54);
            v.y = 0;
            v.z = COS(D_800DA548->unk54);
            SET(push, 0, 0, 0);
            if (D_800DA548->unk1C.z > 0) {
                SUB(d, v, D_800DA548->unk78.c);
            } else {
                SUB(d, D_800DA548->unk78.c, v);
            }
            n = math_vector_length(&d);
            if (n > 0) {
                math_divide_vector(&d, &d, n);
                math_scale_vector(&push, &d, -math_mul_fixed(n, 0x40000));
            }
            SUB(f, D_800DA540->x3C4, D_800DA540->x3D0);
            f.x = math_mul_fixed(f.x, -0x50000);
            f.y = math_mul_fixed(f.y, -0xA0000);
            f.z = math_mul_fixed(f.z, -0x50000);
            n = math_mul_fixed(f.x, f.x) + math_mul_fixed(f.z, f.z);
            if (n > 0x64000 && D_800DA544->x288 > 0x8000) {
                hitv = f;
                hit = 1;
            }
            if (!hit) {
                f.y -= 0x4000;
            }
            k = 0x10000 - D_800D6EC0;
            if (k < 0) {
                k = 0;
            } else if (k > 0x8000) {
                k = 0x8000;
            }
            math_scale_vector(&D_800DA548->unk60, &D_800DA548->unk60, math_mul_fixed(k, 0xC937) + 0x8000);
            math_rotate_vector_inverse(&d, &f, D_800DA548->unk8);
            f = d;
            if (!hit) {
                ADD(f, f, push);
            } else {
                SET(D_800DA548->unk60, 0, 0, 0);
            }
            SUB(d, D_800DA548->unk28, D_800DA548->unk1C);
            math_cross_product(&m, &f, &d);
            w.x = -math_mul_fixed(m.x, D_800DA548->unk6C.x);
            w.y = -math_mul_fixed(m.y, D_800DA548->unk6C.y);
            w.z = -math_mul_fixed(m.z, D_800DA548->unk6C.z);
            math_scale_vector(&w, &w, D_800D6EC0);
            D_800DA548->unk60.x += w.x;
            D_800DA548->unk60.y += w.y;
            D_800DA548->unk60.z = 0;
        } else {
            SET(w, 0, 0, 0);
        }
        D_800DA548->flags |= 8;
        if (!hit && !(D_800DA548->flags & 4) && D_800DA540->x72C < 0x7AF) {
            D_800DA548->flags &= ~8;
        }
        if (D_800DA548->flags & 8) {
            math_scale_vector(&r, &D_800DA548->unk60, D_800D6EC0);
            math_scale_vector(&w, &w, D_800D6EC0 / 2);
            SUB(r, r, w);
            rot.x = math_mul_fixed(r.x, 0x28B);
            rot.y = math_mul_fixed(r.y, 0x28B);
            rot.z = math_mul_fixed(r.z, 0x28B);
            math_rotate_axes(&D_800DA548->unk78, &rot);
        } else {
            SET(D_800DA548->unk60, 0, 0, 0);
        }
        if (!hit && !(D_800DA548->flags & 4)) {
            n = math_dot_product(&D_800DA548->unk78.c, D_800DA4A4[D_800DA540->xABA]);
            if ((D_800DA548->flags & 8) && ((D_800DA548->unk1C.z < 0 && n < 0) || (D_800DA548->unk1C.z > 0 && n > 0))) {
                math_scale_vector(&d, D_800DA4A4[D_800DA540->xABA], n);
                SUB(d, D_800DA548->unk78.c, d);
                math_divide_vector(&D_800DA548->unk78.c, &d, math_vector_length(&d));
                D_800DA548->unk78.a.y = 0;
                math_scale_vector(&d, &D_800DA548->unk78.c, math_dot_product(&D_800DA548->unk78.c, &D_800DA548->unk78.a));
                SUB(d, D_800DA548->unk78.a, d);
                math_divide_vector(&D_800DA548->unk78.a, &d, math_vector_length(&d));
                math_cross_product(&d, &D_800DA548->unk78.c, &D_800DA548->unk78.a);
                math_divide_vector(&D_800DA548->unk78.b, &d, math_vector_length(&d));
                math_scale_vector(&D_800DA548->unk60, D_800DA4A4[D_800DA540->xABA], math_dot_product(D_800DA4A4[D_800DA540->xABA], &D_800DA548->unk60));
            }
            k = math_mul_fixed(D_800DA53C * 0x1680, 0x8000);
            if (D_800DA548->unk1C.z < 0) {
                k = -k;
            }
            rot.x = k / 360 >> 4;
            rot.y = 0;
            rot.z = 0;
            put(&rot);
        } else {
            math_set_matrix_x_axis(&D_800DA548->unk78.a, D_800DA548->unk4);
            math_set_matrix_y_axis(&D_800DA548->unk78.b, D_800DA548->unk4);
            math_set_matrix_z_axis(&D_800DA548->unk78.c, D_800DA548->unk4);
        }
    } else {
        hit = 0;
        rot.x = 0;
        rot.y = 0;
        rot.z = -(math_mul_fixed(D_800DA53C * 0x1680, 0x50000) / 360 >> 4);
        put(&rot);
    }
    car_place_loose_panel();
    if (hit) {
        car_throw_off_panel(&hitv);
    }
}
