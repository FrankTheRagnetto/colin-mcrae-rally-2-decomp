/* trk_build_knockable_model - Builds a separate, movable copy of a roadside object's model, turned straight and with the direction each face looks, so it can tumble when hit. Shapes using more than 300 points are refused. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { s32 m[9]; Vec t; } Mtx;
typedef struct { s16 x, y, z, pad; } SVec;
typedef struct { u8 b[4]; } Mat;
typedef struct { u8 pad0[3]; u8 mat; u8 uv[6]; u8 padA[2]; u32 v; } Tri;
typedef struct { u16 n; u16 unk2; Tri *tri; SVec *vtx; u8 unkC[3]; u8 ang; } Geo;
typedef struct { Mat *mats; s32 unk4; s32 unk8; s32 unkC; Geo geo; } Src;
typedef struct { u8 uv[6]; u8 mat; u8 unk7; u32 v; } OTri;
typedef struct { s16 x, y, z, nz, nx, ny; } OVtx;
typedef struct { s16 unk0; u16 n; OTri *tri; OVtx *vtx; u8 unkC; u8 unkD; u8 padE[2]; } Mesh;
typedef struct { s32 unk0; Mat *mats; s32 unk8; u8 padC[0xC]; Mesh mesh; u8 pad28[0x20]; u8 unk48; u8 unk49; s16 unk4A; } Obj;
extern s16 D_80013140[];
extern s32 D_80049E84;
extern Vec D_800582D8;
extern Vec D_800582E8;
extern Vec D_800582F8;
extern Vec D_80058308;
extern Mtx D_80058318;
extern Vec D_80058348[3];
void math_set_matrix_x_axis(Vec *, Mtx *);
void math_set_matrix_y_axis(Vec *, Mtx *);
void math_set_matrix_z_axis(Vec *, Mtx *);
void *sys_alloc_memory(s32);
void math_rotate_vector_inverse(Vec *, Vec *, Mtx *);
s32 math_vector_length(Vec *);
void math_divide_vector(Vec *, Vec *, s32);
void math_cross_product(Vec *, Vec *, Vec *);
#define SIN(a) (D_80013140[(a) & 0xFFF] * 4)
#define COS(a) (D_80013140[((a) + 0x400) & 0xFFF] * 4)
#define MINMAX(v, lo, hi) if (hi < v) { hi = v; } else if (v < lo) { lo = v; }
#define SUB(d, a, b) (d)->x = (a)->x - (b)->x; (d)->y = (a)->y - (b)->y; (d)->z = (a)->z - (b)->z

typedef struct { u32 a : 10, b : 10, c : 10, d : 2; } B3;
Obj *trk_build_knockable_model(Src *src) {
    Obj *out = 0;
    Tri *tri;
    SVec *vtx;
    OTri *otri;
    Mesh *mesh;
    Geo *geo;
    s32 n;
    s32 i;
    s32 j;
    s32 lo;
    s32 hi;
    s32 mlo;
    s32 mhi;
    s16 *sn;
    s16 *cs;
    s32 matSize;
    s32 nm;
    s32 triSize;
    s32 size;
    s32 count;
    s32 a;
    s32 b;
    s32 c;
    s32 m;
    u32 w;

    if (src != 0) {
        geo = &src->geo;
        tri = geo->tri;
        vtx = geo->vtx;
        n = src->geo.n;
        sn = &D_80013140[src->geo.ang * 16];
        cs = &D_80013140[(src->geo.ang * 16 + 0x400) & 0xFFF];
        D_800582E8.x = *sn * 4;
        D_800582E8.y = 0;
        D_800582E8.z = *cs * 4;
        math_set_matrix_x_axis(&D_800582E8, &D_80058318);
        D_800582E8.x = 0;
        D_800582E8.y = 0x10000;
        D_800582E8.z = 0;
        math_set_matrix_y_axis(&D_800582E8, &D_80058318);
        D_800582E8.x = -(*cs * 4);
        D_800582E8.y = 0;
        D_800582E8.z = *sn * 4;
        math_set_matrix_z_axis(&D_800582E8, &D_80058318);
        lo = tri[0].v & 0x3FF;
        hi = lo;
        mlo = tri[0].mat;
        mhi = mlo;
        for (i = 0; i < n; i++) {
a = tri[i].v & 0x3FF;b = (tri[i].v >> 10) & 0x3FF;c = (tri[i].v >> 20) & 0x3FF;
            MINMAX(a, lo, hi);
            MINMAX(b, lo, hi);
            MINMAX(c, lo, hi);
            MINMAX(tri[i].mat, mlo, mhi);
        }
        count = hi - lo + 1;
        { s32 nm = mhi - mlo + 1; if (count > 300) return 0; matSize = nm * 4; }
        triSize = n * 12;
        { s32 x = triSize + sizeof(Obj); size = matSize + x + count * 12; }
        out = sys_alloc_memory(size);
out->mats = (Mat *)(out + 1); nm = src->unk4; D_80049E84 = size; out->unk48 = 0; out->unk49 = 0; out->unk4A = 0; mesh = &out->mesh; mesh->unk0 = 0; out->unk8 = nm;         mesh->n = n;
        mesh->tri = (OTri *)((u8 *)out->mats + matSize);
        mesh->vtx = (OVtx *)((u8 *)mesh->tri + triSize);
        mesh->unkC = 0;
        mesh->unkD = 0xFF;
        for (i = 0, j = mlo; j <= mhi; i++, j++) {
            out->mats[i] = src->mats[j];
        }
        for (i = 0, j = lo; j <= hi; i++, j++) {
            D_800582D8.x = vtx[j].x << 11;
            D_800582D8.y = vtx[j].y << 11;
            D_800582D8.z = vtx[j].z << 11;
            math_rotate_vector_inverse(&D_800582E8, &D_800582D8, &D_80058318);
            mesh->vtx[i].x = D_800582E8.x >> 11;
            mesh->vtx[i].y = D_800582E8.y >> 11;
            mesh->vtx[i].z = D_800582E8.z >> 11;
            mesh->vtx[i].nx = 0;
            mesh->vtx[i].ny = 0;
            mesh->vtx[i].nz = 0;
        }
        otri = mesh->tri;
        for (i = 0; i < n; i++) {
{ s32 a, b, c, m; u32 z; w = tri[i].v; b = ((w >> 10) & 0x3FF) - lo; otri[i].uv[0] = tri[i].uv[0]; otri[i].uv[1] = tri[i].uv[1]; otri[i].uv[2] = tri[i].uv[2]; otri[i].uv[3] = tri[i].uv[3]; otri[i].uv[4] = tri[i].uv[4]; otri[i].uv[5] = tri[i].uv[5]; m = tri[i].mat; a = (w & 0x3FF) - lo; c = ((w >> 20) & 0x3FF) - lo; otri[i].unk7 = 0; otri[i].v = (((a * 3) & 0xFFF003FF | ((b * 3) << 10)) & 0xC00FFFFF) | ((c * 3) << 20); otri[i].mat = m - mlo;  }

        }
        for (i = 0; i < n; i++) {
            u32 ia = (otri[i].v & 0x3FF) / 3;
            u32 ib = ((otri[i].v >> 10) & 0x3FF) / 3;
            u32 ic = ((otri[i].v >> 20) & 0x3FF) / 3;

            D_80058348[0].x = mesh->vtx[ia].x << 11;
            D_80058348[0].y = mesh->vtx[ia].y << 11;
            D_80058348[0].z = mesh->vtx[ia].z << 11;
            D_80058348[1].x = mesh->vtx[ib].x << 11;
            D_80058348[1].y = mesh->vtx[ib].y << 11;
            D_80058348[1].z = mesh->vtx[ib].z << 11;
            D_80058348[2].x = mesh->vtx[ic].x << 11;
            D_80058348[2].y = mesh->vtx[ic].y << 11;
            D_80058348[2].z = mesh->vtx[ic].z << 11;
            SUB(&D_800582E8, D_80058348 + 1, D_80058348);
            SUB(&D_800582F8, D_80058348 + 2, D_80058348);
            math_divide_vector(&D_800582E8, &D_800582E8, math_vector_length(&D_800582E8));
            math_divide_vector(&D_800582F8, &D_800582F8, math_vector_length(&D_800582F8));
            math_cross_product(&D_80058308, &D_800582E8, &D_800582F8);
            math_divide_vector(&D_80058308, &D_80058308, math_vector_length(&D_80058308));
            mesh->vtx[ia].nx = D_80058308.x >> 4;
            mesh->vtx[ia].ny = D_80058308.y >> 4;
            mesh->vtx[ia].nz = D_80058308.z >> 4;
            mesh->vtx[ib].nx = D_80058308.x >> 4;
            mesh->vtx[ib].ny = D_80058308.y >> 4;
            mesh->vtx[ib].nz = D_80058308.z >> 4;
            mesh->vtx[ic].nx = D_80058308.x >> 4;
            mesh->vtx[ic].ny = D_80058308.y >> 4;
            mesh->vtx[ic].nz = D_80058308.z >> 4;
        }
    }
    return out;
}
