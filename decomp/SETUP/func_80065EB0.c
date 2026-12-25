/* car_place_shown_wheels - Puts the four wheels of the shown car the right way round, left and right mirrored, and makes them narrower when one special kind of tyre is chosen. It also works out spin and lean, but never uses them. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 x, y, z; } V;
typedef struct { V r[3]; } M33;
typedef struct { s16 x, y, z, pad; } SV;
typedef struct { u8 pad[0x48]; s32 m[12]; } Part;
typedef struct { u8 kind; u8 pad[11]; Part *part[4]; } Body;
typedef struct { Body *body; u8 pad[0x120]; s32 ang; u8 p2[0x10]; } Obj;
typedef struct { u8 pad[0x23C]; s32 spin[4]; u8 p2[0x30]; } Phys;
extern M33 D_8005B400;
extern M33 D_8005B424;
extern Obj D_80079244[];
extern Phys D_8007A150[];
s32 math_mul_fixed(s32, s32);
void math_scale_vector(V *, V *, s32);
void math_get_matrix_z_axis(V *, s32 *);
void math_set_matrix_x_axis(V *, s32 *);
void math_set_matrix_z_axis(V *, s32 *);
void math_set_matrix_y_axis(V *, s32 *);
s32 menu_get_setup_item(s32, s32);
u8 car_needs_narrow_tyres(u8, s8);

void car_place_shown_wheels(s32 arg0) {
    V z, v;
    SV sv;
    Obj *o = &D_80079244[arg0];
    Phys *p = &D_8007A150[arg0];
    M33 a = D_8005B400;
    M33 b = D_8005B424;
    s32 i;
    s16 rot; s32 spin;

    o->ang += 0xA0000;
    if (o->ang > 0x1680000) o->ang -= 0x1680000;
    rot = (o->ang / 360) >> 4;
    for (i = 0; i < 4; i++) {
        spin = (math_mul_fixed(0x50000, (*p).spin[i]) / 360) >> 4;
        if (!(i & 1)) {
            math_set_matrix_x_axis(&a.r[0], o->body->part[i]->m);
            math_set_matrix_y_axis(&a.r[1], o->body->part[i]->m);
            math_set_matrix_z_axis(&a.r[2], o->body->part[i]->m);
            sv.x = spin;
            sv.y = 0;
            sv.z = -rot;
        } else {
            math_set_matrix_x_axis(&b.r[0], o->body->part[i]->m);
            math_set_matrix_y_axis(&b.r[1], o->body->part[i]->m);
            math_set_matrix_z_axis(&b.r[2], o->body->part[i]->m);
            sv.x = spin;
            sv.y = 0;
            sv.z = rot;
        }
        z.x = 0; z.y = 0; z.z = 0;
        if (car_needs_narrow_tyres(o->body->kind, menu_get_setup_item(arg0, 0))) {
            math_get_matrix_z_axis(&v, o->body->part[i]->m);
            math_scale_vector(&v, &v, 0x9999);
            math_set_matrix_z_axis(&v, o->body->part[i]->m);
        }
    }
}
