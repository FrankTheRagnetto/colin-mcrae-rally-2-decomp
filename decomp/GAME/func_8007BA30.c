/* cam_apply_to_scene - Puts the finished camera position into the picture, raising it and tilting it slightly when it would sit too close to the ground. */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { Vec r, u, f, pos; } Mtx;
typedef struct { s32 unk0, unk4; Mtx m; s32 unk38, unk3C, unk40, unk44, unk48, unk4C, unk50; } Rec;
typedef struct { u8 pad0[0x70]; s32 unk70; } Part;
typedef struct { u8 pad0[0x6D8]; Part *unk6D8; Part *unk6DC; } Car;
typedef struct { u8 pad0[0x48]; Mtx m; } Node;
extern Rec D_800DACE4[];
extern s32 D_800DAD8C[];
extern Node *D_800DAD94[];
extern Car *D_800DE5D0[];
s32 math_mul_fixed(s32, s32);
void math_cross_product(Vec *, Vec *, Vec *);
void math_scale_vector(Vec *, Vec *, s32);
s32 math_dot_product(Vec *, Vec *);
void gfx_mark_node_changed(void *);
void math_set_matrix(void *, void *);
void math_get_matrix_x_axis(void *, void *);
void math_get_matrix_z_axis(void *, void *);
void math_set_matrix_x_axis(void *, void *);
void math_set_matrix_z_axis(void *, void *);
void math_set_matrix_y_axis(void *, void *);
void math_normalize_vector(Vec *, Vec *);
s32 math_get_vector_length(Vec *);

void cam_apply_to_scene(u8 arg0) {
    Mtx m;
    Vec v40, v50, v60, v70;
    s32 dy, s1, s5, v;
    Car *car;
    Node *node;

    m = D_800DACE4[arg0].m;
    D_800DAD8C[arg0] = D_800DACE4[arg0].unk44;
    dy = D_800DACE4[arg0].unk50;
    v = D_800DACE4[arg0].unk38;
    s1 = D_800DACE4[arg0].unk48;
    s5 = D_800DACE4[arg0].unk4C;
    if (dy != 0) {
        s32 t;
        car = D_800DE5D0[arg0];
        t = math_mul_fixed(v, dy);
        car->unk6D8->unk70 += t;
        car->unk6DC->unk70 += t;
        m.pos.y += dy;
        dy = math_mul_fixed(dy, s1);
        if (s5 != 0 && dy != 0) {
            s32 n;
            math_get_matrix_z_axis(&v50, &m);
            v60 = v50;
            v60.y = 0;
            n = math_get_vector_length(&v60);
            math_scale_vector(&v60, &v60, v50.y);
            v60.y = -n;
            math_scale_vector(&v70, &v50, s5);
            math_scale_vector(&v60, &v60, dy);
            v50.x = v70.x + v60.x;
            v50.y = v70.y + v60.y;
            v50.z = v70.z + v60.z;
            math_normalize_vector(&v50, &v50);
            math_set_matrix_z_axis(&v50, &m);
            math_get_matrix_x_axis(&v40, &m);
            math_scale_vector(&v70, &v50, math_dot_product(&v40, &v50));
            v40.x -= v70.x;
            v40.y -= v70.y;
            v40.z -= v70.z;
            math_normalize_vector(&v40, &v40);
            math_set_matrix_x_axis(&v40, &m);
            math_cross_product(&v70, &v50, &v40);
            math_set_matrix_y_axis(&v70, &m);
        }
    }
    node = D_800DAD94[arg0];
    math_set_matrix(&m, &node->m);
    gfx_mark_node_changed(node);
}
