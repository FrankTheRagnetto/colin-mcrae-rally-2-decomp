/* car_copy_clean_body - Keeps a clean copy of every body part of the car model, with the direction of the surface at each point, so the car can be dented and later made as new. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { s8 x, y, z; } CVec;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s16 x, y, z; u8 f6, f7, f8; u8 r, g, b; } Src;
typedef struct { s16 x, y, z; u8 f6, f7, f8; CVec n; CVec c; } Dst;
typedef struct { u8 p[8]; Src *v; } Mesh;
typedef struct { u8 p[0x14]; u8 f14; } Mat;
typedef struct { Mesh *mesh[15]; Mat *mat[132]; u16 n[15]; u8 count; } Model;
extern Dst **D_8007A120[];
extern u8 *D_8007BF20[];
void *sys_alloc_memory(s32);
s32 math_vector_length(Vec *);
void math_divide_vector(Vec *, Vec *, s32);

void car_copy_clean_body(s32 arg0, s32 arg1, Model *m) {
    s32 i, j;

    D_8007A120[arg0] = sys_alloc_memory(m->count * 4);
    D_8007BF20[arg0] = sys_alloc_memory(m->count);
    for (i = 0; i < m->count; i++) {
        D_8007A120[arg0][i] = sys_alloc_memory(m->n[i] * 0x10);
        D_8007BF20[arg0][i] = m->mat[i]->f14;
        for (j = 0; j < m->n[i]; j++) {
            CVec old;
            Col col;
            Vec v;
            Vec w;
            s32 t, len;
            Dst *d = &D_8007A120[arg0][i][j];
            Src *s = &m->mesh[i]->v[j];

            d->x = s->x;
            d->y = s->y;
            d->z = s->z;
            d->f6 = s->f6;
            d->f7 = s->f7;
            d->f8 = s->f8;
            v.x = d->x << 11;
            v.y = d->y << 11;
            v.z = d->z << 11;
            if (v.x >= 0) d->c.x = -0x7F; else d->c.x = 0x7F;
            if (v.y >= 0) d->c.y = -0x7F; else d->c.y = 0x7F;
            if (v.z >= 0) d->c.z = -0x7F; else d->c.z = 0x7F;
            col.r = s->r;
            col.g = s->g;
            col.b = s->b;
            col.a = 0xFF;
            old.x = d->c.x;
            old.y = d->c.y;
            old.z = d->c.z;
            t = col.r - 0x80;
            if (t < -0x7F) t = -0x7F; else if (t > 0x7F) t = 0x7F;
            d->c.x = t;
            t = col.g - 0x80;
            if (t < -0x7F) t = -0x7F; else if (t > 0x7F) t = 0x7F;
            d->c.y = t;
            t = col.b - 0x80;
            if (t < -0x7F) t = -0x7F; else if (t > 0x7F) t = 0x7F;
            d->c.z = t;
            w.x = -(d->c.x << 9);
            w.y = -(d->c.y << 9);
            w.z = -(d->c.z << 9);
            len = math_vector_length(&w);
            if (len == 0) {
                d->n.x = 0;
                d->n.y = 0;
                d->n.z = 0;
            } else {
                math_divide_vector(&w, &w, len);
                t = w.x >> 9;
                if (t > 0x7F) t = 0x7F; else if (t < -0x7F) t = -0x7F;
                d->n.x = t;
                t = w.y >> 9;
                if (t > 0x7F) t = 0x7F; else if (t < -0x7F) t = -0x7F;
                d->n.y = t;
                t = w.z >> 9;
                if (t > 0x7F) t = 0x7F; else if (t < -0x7F) t = -0x7F;
                d->n.z = t;
            }
        }
    }
}
