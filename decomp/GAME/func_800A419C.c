/* trk_build_object_collisions - At stage load, lists all roadside objects you can hit, separates those that can be knocked down from solid ones, and works out a box or a round shape for each. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { s32 m[3][3]; Vec t; } Frame;
typedef struct { s16 a, b, c, w, d, h; u8 type; } Def;
typedef struct { u8 p[8]; Def *def; s32 fl; u8 q[0xD]; u8 n; u8 f1E; u8 ang; } Kind;
typedef struct { s32 f0; Vec pos; Kind *kind; s32 col; } Node;
typedef struct { s32 v[3]; } Box;
typedef struct { s32 r; Box *box; } Ent;
typedef struct { Node *node; Ent *ent; } Ref;
typedef struct { s32 x, z; s32 mesh; Node *node; s32 p[3]; } Sec;
extern s16 D_80013140[];
#define AA ang * 16
extern s32 D_80049E98;
extern Sec *D_8005837C;
extern s32 D_800DEABC;
extern u32 D_800DEAC4;
extern s32 D_800DEAC8;
extern Ref *D_800DEACC;
extern u16 *D_800DEAD0;
extern s16 *D_800DEAD4;
extern Ref **D_800DEAD8;
extern u8 *D_800DEADC;
extern u16 *D_800DEAE0;
extern Ref *D_800DEAE4;
extern s16 *D_800DEAE8;
extern Ref **D_800DEAEC;
extern Box *D_800DEAF0;
extern Def *D_800DEAF4;
extern Ent *D_800DEAF8;
extern u8 *D_800DEAFC;
s32 math_mul_fixed(s32, s32);
void math_rotate_vector(Vec *, Vec *, Frame *);
s32 math_vector_length(Vec *);
void sys_fill_memory(void *, s32, s32);
s32 track_get_start_time_of_day(void);
s32 race_get_view_count(void);
void *sys_alloc_memory(s32);
void math_get_matrix_x_axis(Vec *, Frame *);
void math_get_matrix_y_axis(Vec *, Frame *);
void math_get_matrix_z_axis(Vec *, Frame *);
void math_set_matrix_x_axis(Vec *, Frame *);
void math_set_matrix_z_axis(Vec *, Frame *);
void math_set_matrix_y_axis(Vec *, Frame *);
Node *trk_get_next_object_in_square(Node *);
void sys_register_cleanup(void (*)(void), s32);
void trk_measure_object_box(Vec *, Vec *, Ent *);
void trk_free_object_collisions(void);
void trk_prepare_knockable_models(void);
void trk_hide_knocked_copies(void);
static __inline__ s32 SIN(s16 a) { return D_80013140[a & 0xFFF] * 4; }
static __inline__ s32 COS(s16 a) { return D_80013140[(a + 0x400) & 0xFFF] * 4; }

void trk_build_object_collisions(void) {
    Vec pts[8];
    Vec v;
    Vec ax[3];
    Vec s;
    Frame m;
    s32 nEnt;
    u32 i, j;
    u32 nA, nB, nBox;
    s32 e, cB, cA, box;
    Node *o;
    s32 idx;
    Def *d;
    Ref *p;

    D_800DEAF8 = 0;
    D_800DEAEC = 0;
    D_800DEAD8 = 0;
    D_800DEACC = 0;
    D_800DEADC = 0;
    D_800DEAE4 = 0;
    D_800DEAFC = 0;
    D_800DEAF0 = 0;
    D_800DEAD0 = 0;
    D_800DEAE0 = 0;
    D_800DEAE8 = 0;
    D_800DEAD4 = 0;
    nEnt = D_800DEAC8;
    if (D_80049E98 != 0) {
        D_800DEAE8 = sys_alloc_memory(D_80049E98 * 2);
        D_800DEAD4 = sys_alloc_memory(D_80049E98 * 2);
    }
    for (i = 0; i < D_80049E98; i++) {
        D_800DEAE8[i] = -1;
        D_800DEAD4[i] = -1;
    }
    nA = 0;
    nB = 0;
    nBox = 0;
    D_800DEAC4 = 0;
    D_800DEABC = 0;
    for (i = 0; i < D_80049E98; i++) {
        for (o = D_8005837C[i].node; o; o = trk_get_next_object_in_square(o)) {
            if (o->kind != 0 && o->kind->n != 0) {
                if ((o->kind->fl & 0x2004000) == 0x2000000) {
                    D_800DEAC4 += o->kind->n;
                    if (D_800DEAD4[i] == -1) {
                        D_800DEAD4[i] = nA++;
                    }
                } else {
                    D_800DEABC += o->kind->n;
                    if (D_800DEAE8[i] == -1) {
                        D_800DEAE8[i] = nB++;
                    }
                }
                for (j = 0; j < o->kind->n; j++) {
                    d = &o->kind->def[j];
                    if (d->type == 0) nBox++;
                }
            }
            if ((u16)track_get_start_time_of_day() >= 0x834 && (u8)race_get_view_count() >= 2) {
                o->col = (o->col & 0xFFFFFF) + 0xC8000000;
            }
        }
    }
    if (nEnt != 0) {
        D_800DEAF8 = sys_alloc_memory(nEnt * 8);
        sys_fill_memory(D_800DEAF8, 0, nEnt * 8);
    }
    if (nB != 0) {
        D_800DEAEC = sys_alloc_memory(nB * 4);
        D_800DEAD0 = sys_alloc_memory(nB * 2);
        sys_fill_memory(D_800DEAEC, 0, nB * 4);
        sys_fill_memory(D_800DEAD0, 0, nB * 2);
    }
    if (nA != 0) {
        D_800DEAD8 = sys_alloc_memory(nA * 4);
        D_800DEAE0 = sys_alloc_memory(nA * 2);
    }
    if (D_800DEABC != 0) {
        D_800DEACC = sys_alloc_memory(D_800DEABC * 8);
    }
    if (D_800DEAC4 != 0) {
        D_800DEAE4 = sys_alloc_memory(D_800DEAC4 * 8);
        D_800DEADC = sys_alloc_memory(D_800DEAC4);
        D_800DEAFC = sys_alloc_memory(D_800DEAC4);
    }
    if (nBox != 0) {
        D_800DEAF0 = sys_alloc_memory(nBox * 12);
        sys_fill_memory(D_800DEAF0, 0, nBox * 12);
    }
    for (i = 0; i < nB; i++) {
        D_800DEAEC[i] = 0;
        D_800DEAD0[i] = 0;
    }
    for (i = 0; i < nA; i++) {
        D_800DEAD8[i] = 0;
        D_800DEAE0[i] = 0;
    }
    for (i = 0; i < D_80049E98; i++) {
        for (o = D_8005837C[i].node; o; o = trk_get_next_object_in_square(o)) {
            if (o->kind != 0 && o->kind->n != 0) {
                if ((o->kind->fl & 0x2004000) == 0x2000000) {
                    idx = D_800DEAD4[i];
                    if (idx != -1) D_800DEAE0[idx] += o->kind->n;
                } else {
                    idx = D_800DEAE8[i];
                    if (idx != -1) D_800DEAD0[idx] += o->kind->n;
                }
            }
        }
    }
    p = D_800DEAE4;
    for (i = 0; i < nA; i++) {
        D_800DEAD8[i] = p;
        p += D_800DEAE0[i];
    }
    p = D_800DEACC;
    for (i = 0; i < nB; i++) {
        D_800DEAEC[i] = p;
        p += D_800DEAD0[i];
    }
    for (i = 0; i < D_800DEAC4; i++) {
        D_800DEADC[i] = 0xFF;
        D_800DEAFC[i] = 1;
    }
    sys_register_cleanup(trk_free_object_collisions, 0);
    box = 0;
    for (i = 0; i < D_80049E98; i++) {
        cB = 0;
        cA = 0;
        for (o = D_8005837C[i].node; o; o = trk_get_next_object_in_square(o)) {
            if (o->kind != 0 && o->kind->n != 0) {
                s32 k;
                e = ((u32)o->kind->def - (u32)D_800DEAF4) / 14;
                for (k = 0; k < o->kind->n; k++) {
                    Box *b;
                    u8 ang;
                    d = &o->kind->def[k];
                    if ((o->kind->fl & 0x2004000) == 0x2000000) {
                        idx = D_800DEAD4[i];
                        if (idx != -1) {
                            p = &D_800DEAD8[idx][cA++];
                        }
                    } else {
                        idx = D_800DEAE8[i];
                        if (idx != -1) {
                            p = &D_800DEAEC[idx][cB++];
                        }
                    }
                    p->node = o;
                    p->ent = &D_800DEAF8[e++];
                    s.x = d->w << 8;
                    s.y = d->d << 8;
                    s.z = d->h << 8;
                    b = &D_800DEAF0[box];
                    if (d->type == 0) {
                        box++;
                        p->ent->box = b;
                        pts[0].x = math_mul_fixed(s.x, 0x8000);
                        pts[0].y = 0;
                        pts[0].z = math_mul_fixed(s.y, 0x8000);
                        pts[1].x = math_mul_fixed(s.x, 0x8000);
                        pts[1].y = 0;
                        pts[1].z = -math_mul_fixed(s.y, 0x8000);
                        pts[2].x = -math_mul_fixed(s.x, 0x8000);
                        pts[2].y = 0;
                        pts[2].z = -math_mul_fixed(s.y, 0x8000);
                        pts[3].x = -math_mul_fixed(s.x, 0x8000);
                        pts[3].y = 0;
                        pts[3].z = math_mul_fixed(s.y, 0x8000);
                        pts[4].x = math_mul_fixed(s.x, 0x8000);
                        pts[4].y = s.z;
                        pts[4].z = math_mul_fixed(s.y, 0x8000);
                        pts[5].x = math_mul_fixed(s.x, 0x8000);
                        pts[5].y = s.z;
                        pts[5].z = -math_mul_fixed(s.y, 0x8000);
                        pts[6].x = -math_mul_fixed(s.x, 0x8000);
                        pts[6].y = s.z;
                        pts[6].z = -math_mul_fixed(s.y, 0x8000);
                        pts[7].x = -math_mul_fixed(s.x, 0x8000);
                        pts[7].y = s.z;
                        pts[7].z = math_mul_fixed(s.y, 0x8000);
                        ang = o->kind->ang;
                        v.x = SIN(AA);
                        v.y = 0;
                        v.z = COS(AA);
                        math_set_matrix_x_axis(&v, &m);
                        v.x = 0;
                        v.y = 0x10000;
                        v.z = 0;
                        math_set_matrix_y_axis(&v, &m);
                        v.x = -COS(AA);
                        v.y = 0;
                        v.z = SIN(AA);
                        math_set_matrix_z_axis(&v, &m);
                        for (j = 0; j < 8; j++) {
                            math_rotate_vector(&v, &pts[j], &m);
                            pts[j] = v;
                        }
                        v.x = pts[0].x - pts[6].x;
                        v.y = pts[0].y - pts[6].y;
                        v.z = pts[0].z - pts[6].z;
                        p->ent->r = math_vector_length(&v);
                        p->ent->r = math_mul_fixed(p->ent->r, 0x8000);
                        math_get_matrix_x_axis(&ax[0], &m);
                        math_get_matrix_y_axis(&ax[1], &m);
                        math_get_matrix_z_axis(&ax[2], &m);
                        trk_measure_object_box(ax, pts, p->ent);
                    } else {
                        p->ent->box = 0;
                        p->ent->r = s.x;
                    }
                }
            }
        }
    }
    trk_prepare_knockable_models();
    trk_hide_knocked_copies();
}
