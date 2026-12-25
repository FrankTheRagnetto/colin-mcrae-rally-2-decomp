/* cam_build_trackside_view - Builds the final trackside picture: camera position, sliding along its path, shaking as a fast car passes close, looking at the car, zoom and tilt. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { s32 m[9]; V t; } M;
typedef struct { u8 id, x1, x2; u8 pad[5]; M m; s32 x38, x3C, x40, x44, x48, x4C; } Cam;
typedef struct { s16 x0, ang; V a, b, c, p, q; u8 pad[0x54 - 0x40]; s32 x54, x58, x5C, x60; u8 p2[8]; } E;
typedef struct { u8 pad[0x72C]; s32 x72C; } Car;
extern s16 D_80013140[];
extern u8 D_800DADA8[];
extern s32 D_800DADB4[];
extern s32 D_800DADD4[];
extern s32 D_800DADF4[];
extern V D_800DAE24[];
extern s32 D_800DAEB4[];
extern E *D_800DAEC4;
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
void math_set_identity_transform(M *);
void math_combine_transforms(M *, M *, M *);
void math_cross_product(V *, V *, V *);
void math_scale_vector(V *, V *, s32);
void math_divide_vector(V *, V *, s32);
s32 math_vector_length(V *);
void math_get_matrix_position(V *, M *);
void func_8002E2A8(V *, M *);
void math_set_matrix_x_axis(V *, M *);
void math_set_matrix_z_axis(V *, M *);
void math_set_matrix_y_axis(V *, M *);
s32 rand(void);
void math_normalize_vector(V *, V *);
s32 math_get_vector_length(V *);
void cam_place_on_car(Cam *, M *);
Car *car_get(s32);

void cam_build_trackside_view(Cam *arg0, M *arg1) {
    V pos, d;
    M m;
    V eye, q, r, n, ax, ay, az;
    u8 id = arg0->id;
    E *e = &D_800DAEC4[D_800DAEB4[id]];
    s32 k, zoom;

    if ((e->ang >= 1013 && e->ang < 1035) || ((s32)e->ang < -1013 ? e->ang >= -1035 : 0)) {
        cam_place_on_car(arg0, arg1);
        return;
    }
    math_get_matrix_position(&eye, arg1);
    pos = e->p;
    if (e->x60 > 0) {
        q.x = e->q.x - e->p.x;
        q.y = e->q.y - e->p.y;
        q.z = e->q.z - e->p.z;
        math_scale_vector(&r, &q, D_800DADF4[id]);
        math_scale_vector(&r, &r, 0x20000);
        pos.x += r.x;
        pos.y += r.y;
        pos.z += r.z;
    }
    if (D_800DADD4[id] < e->x58) {
        k = math_mul_fixed(e->x5C, 0x10000 - math_div_fixed(D_800DADD4[id], e->x58));
        k = math_mul_fixed(k, car_get(arg0->x2)->x72C / 2);
        n.x = (rand() & 0x7FFF) * 2 - 0x8000;
        n.y = (rand() & 0x7FFF) * 2 - 0x8000;
        n.z = (rand() & 0x7FFF) * 2 - 0x8000;
        math_divide_vector(&n, &n, math_vector_length(&n));
        math_scale_vector(&n, &n, k);
        pos.x += n.x;
        pos.y += n.y;
        pos.z += n.z;
    }
    d.x = pos.x - eye.x;
    d.y = pos.y - eye.y;
    d.z = pos.z - eye.z;
    D_800DADD4[id] = math_get_vector_length(&d);
    if (D_800DADA8[id] != 0) {
        az.x = D_800DAE24[id].x - pos.x;
        az.y = D_800DAE24[id].y - pos.y;
        az.z = D_800DAE24[id].z - pos.z;
        math_normalize_vector(&az, &az);
        zoom = D_800DADB4[id];
        ay.x = 0;
        ay.y = 0x10000;
        ay.z = 0;
        math_cross_product(&ax, &ay, &az);
        math_cross_product(&ay, &az, &ax);
        math_normalize_vector(&ax, &ax);
        math_normalize_vector(&ay, &ay);
        math_normalize_vector(&az, &az);
        math_set_matrix_x_axis(&ax, &arg0->m);
        math_set_matrix_y_axis(&ay, &arg0->m);
        math_set_matrix_z_axis(&az, &arg0->m);
    } else {
        math_set_matrix_x_axis(&e->a, &arg0->m);
        math_set_matrix_y_axis(&e->b, &arg0->m);
        math_set_matrix_z_axis(&e->c, &arg0->m);
        zoom = e->x54;
    }
    if (zoom <= 0xFFFF) arg0->x44 = math_mul_fixed(0xB333, 0x10000);
    else arg0->x44 = math_mul_fixed(0xB333, zoom);
    
    arg0->m.t.x = 0;
    arg0->m.t.y = 0;
    arg0->m.t.z = 0;
    math_set_identity_transform(&m);
    m.m[0] = D_80013140[(e->ang + 0x400) & 0xFFF] * 4; m.m[3] = -(D_80013140[e->ang & 0xFFF] * 4); m.m[6] = 0; m.m[1] = D_80013140[e->ang & 0xFFF] * 4; m.m[4] = D_80013140[(e->ang + 0x400) & 0xFFF] * 4; m.m[7] = 0; m.m[2] = 0; m.m[5] = 0; m.m[8] = 0x10000;
    math_combine_transforms(&arg0->m, &m, &arg0->m);
    func_8002E2A8(&pos, &arg0->m);
    arg0->x38 = 0;
    arg0->x3C = 0x1999;
    arg0->x3C = math_mul_fixed(arg0->x3C, 0x50000);
    arg0->x3C = math_mul_fixed(arg0->x3C, math_div_fixed(arg0->x44, 0xB333));
    arg0->x40 = 0;
    arg0->x48 = 0;
    arg0->x4C = 0x10000;
}
