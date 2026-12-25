/* car_separate_touching_cars - Tests whether two cars overlap; if they do, finds where they touch and in which direction, and moves them apart so they no longer sit inside each other. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V3;
typedef struct { u8 pad0[0x10]; V3 n[2]; s32 p28; V3 v[4]; u8 pad5C[0x30]; V3 *pts; V3 *c; } Poly;
typedef struct { u8 pad0[0x244]; V3 w[8]; V3 pos; V3 p2B0; u8 pad2BC[0x2DC]; V3 v598; u8 pad5A4[0x14C]; void *mtx; u8 pad6F4[0x3C6]; s8 id; } Car;
extern Poly *D_800DBBBC, *D_800DBBD8;
extern V3 D_800DBBC0, D_800DBBCC;
extern s8 D_800DBC08[], D_800DBC0C[];
extern V3 D_800DD41C;
extern s8 D_800DE02C[], D_800DE030, D_800DE040[], D_800DE044;
void math_rotate_vector_inverse(V3 *, V3 *, void *);
void math_scale_vector(V3 *, V3 *, s32);
void math_divide_vector(V3 *, V3 *, s32);
s32 math_dot_product(V3 *, V3 *);
s32 math_vector_length(V3 *);
u8 car_collide_box_with_box(Poly *, Poly *, V3 *, s32);
void car_start_push_chain(u8, s8, V3 *, s32);
#define ADD(o, a, b) (o)->x = (a)->x + (b)->x; (o)->y = (a)->y + (b)->y; (o)->z = (a)->z + (b)->z
#define SUB(o, a, b) (o)->x = (a)->x - (b)->x; (o)->y = (a)->y - (b)->y; (o)->z = (a)->z - (b)->z
#define ACC(v) if (math_dot_product(&nrm, v) < 0) { SUB(&nrm, &nrm, v); } else { ADD(&nrm, &nrm, v); }

u8 car_separate_touching_cars(Car *a, Car *b) {
    V3 d, t, avg, nrm, m1, m2;
    s32 i, n;
    u8 ok;

    ok = car_collide_box_with_box(D_800DBBD8, D_800DBBBC, &a->p2B0, 0x8000);
    if (ok) {
        n = 0;
        avg.x = 0; avg.y = 0; avg.z = 0;
        nrm.x = 0; nrm.y = 0; nrm.z = 0;
        if (D_800DE044 > 0) {
            for (i = 0; i < D_800DE044; i++) {
                SUB(&t, &a->w[D_800DE040[i]], &a->pos);
                t.y = 0;
                ADD(&avg, &avg, &t);
                if (D_800DBC0C[i] == 0) {
                    ACC(&D_800DBBBC->n[0]);
                } else {
                    ACC(&D_800DBBBC->n[1]);
                }
            }
            n += D_800DE044;
        }
        if (D_800DE030 > 0) {
            for (i = 0; i < D_800DE030; i++) {
                SUB(&t, &b->w[D_800DE02C[i]], &a->pos);
                t.y = 0;
                ADD(&avg, &avg, &t);
                if (D_800DBC08[i] == 0) {
                    ACC(&D_800DBBD8->n[0]);
                } else {
                    ACC(&D_800DBBD8->n[1]);
                }
            }
            n += D_800DE030;
        }
        math_divide_vector(&avg, &avg, n << 16);
        math_divide_vector(&nrm, &nrm, math_vector_length(&nrm));
        if (D_800DE044 == 0 || D_800DE030 == 0) {
            math_scale_vector(&t, &nrm, math_dot_product(&D_800DBBC0, &nrm));
            SUB(&m1, &t, &D_800DBBC0);
            ADD(D_800DBBD8->c, D_800DBBD8->c, &m1);
            for (i = 0; i < 8; i++) {
                ADD(&D_800DBBD8->pts[i], &D_800DBBD8->pts[i], &m1);
            }
            for (i = 0; i < 4; i++) {
                ADD(&D_800DBBD8->v[i], &D_800DBBD8->v[i], &m1);
            }
            car_start_push_chain(a->id, b->id, &t, 1);
            math_scale_vector(&t, &nrm, math_dot_product(&D_800DBBCC, &nrm));
            SUB(&m2, &t, &D_800DBBCC);
            ADD(D_800DBBBC->c, D_800DBBBC->c, &m2);
            for (i = 0; i < 8; i++) {
                ADD(&D_800DBBBC->pts[i], &D_800DBBBC->pts[i], &m2);
            }
            for (i = 0; i < 4; i++) {
                ADD(&D_800DBBBC->v[i], &D_800DBBBC->v[i], &m2);
            }
            car_start_push_chain(b->id, a->id, &t, 1);
        }
        D_800DD41C = nrm;
        math_rotate_vector_inverse(&a->v598, &avg, a->mtx);
        ADD(&avg, &avg, D_800DBBD8->c);
        SUB(&d, &avg, D_800DBBBC->c);
        math_rotate_vector_inverse(&b->v598, &d, b->mtx);
    }
    return ok;
}
