/* car_save_body_shape - Keeps a copy of the undamaged shape of a car's body panels, point by point, so the dents can be undone later. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef int s32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { u8 r, g, b, cd; } Col;
typedef struct { s16 x, y, z; u8 unk6, unk7, unk8, r, g, b; } Src;
typedef struct { s16 x, y, z; u8 unk6, unk7, unk8; s8 n9, nA, nB, nC, nD, nE, nF; } Dst;
typedef struct { s32 unk0, unk4; Src *verts; } Mesh;
typedef struct { u8 p0[0x14]; u8 unk14; } Mat;
typedef struct { Mesh *mesh[15]; Mat *mat[249]; s32 cnt[15]; s32 n; } Model;
extern Dst ***D_800D6F68;
extern u8 **D_800D6F6C;
void *sys_alloc_memory(s32);
void math_divide_vector(Vec *, Vec *, s32);
s32 math_vector_length(Vec *);

void car_save_body_shape(s32 arg0, s32 arg1, Model *arg2) {
    Col old;
    Col c;
    Vec p, n;
    s32 i, j, k, len;

    D_800D6F68[arg0] = sys_alloc_memory(arg2->n * 4);
    D_800D6F6C[arg0] = sys_alloc_memory(arg2->n);
    for (i = 0; i < arg2->n; i++) {
        D_800D6F68[arg0][i] = sys_alloc_memory(arg2->cnt[i] * 16);
        D_800D6F6C[arg0][i] = arg2->mat[i]->unk14;
        for (j = 0; j < arg2->cnt[i]; j++) {
            Dst *d = &D_800D6F68[arg0][i][j];
            Src *s = &arg2->mesh[i]->verts[j];

            d->x = s->x;
            d->y = s->y;
            d->z = s->z;
            d->unk6 = s->unk6;
            d->unk7 = s->unk7;
            d->unk8 = s->unk8;
            p.x = d->x << 11;
            p.y = d->y << 11;
            p.z = d->z << 11;
            if (p.x >= 0) {
                d->nC = -0x7F;
            } else {
                d->nC = 0x7F;
            }
            if (p.y >= 0) {
                d->nD = -0x7F;
            } else {
                d->nD = 0x7F;
            }
            if (p.z >= 0) {
                d->nE = -0x7F;
            } else {
                d->nE = 0x7F;
            }
            c.r = s->r;
            c.g = s->g;
            c.b = s->b;
            c.cd = 0xFF;
            old.r = d->nC;
            old.g = d->nD;
            old.b = d->nE;
            k = c.r - 0x80;
            if (k < -0x7F) {
                k = -0x7F;
            } else if (k > 0x7F) {
                k = 0x7F;
            }
            d->nC = k;
            k = c.g - 0x80;
            if (k < -0x7F) {
                k = -0x7F;
            } else if (k > 0x7F) {
                k = 0x7F;
            }
            d->nD = k;
            k = c.b - 0x80;
            if (k < -0x7F) {
                k = -0x7F;
            } else if (k > 0x7F) {
                k = 0x7F;
            }
            d->nE = k;
            n.x = -(d->nC << 9);
            n.y = -(d->nD << 9);
            n.z = -(d->nE << 9);
            len = math_vector_length(&n);
            if (len == 0) {
                d->n9 = 0;
                d->nA = 0;
                d->nB = 0;
            } else {
                math_divide_vector(&n, &n, len);
                k = n.x >> 9;
                if (k > 0x7F) {
                    k = 0x7F;
                } else if (k < -0x7F) {
                    k = -0x7F;
                }
                d->n9 = k;
                k = n.y >> 9;
                if (k > 0x7F) {
                    k = 0x7F;
                } else if (k < -0x7F) {
                    k = -0x7F;
                }
                d->nA = k;
                k = n.z >> 9;
                if (k > 0x7F) {
                    k = 0x7F;
                } else if (k < -0x7F) {
                    k = -0x7F;
                }
                d->nB = k;
            }
        }
    }
}
