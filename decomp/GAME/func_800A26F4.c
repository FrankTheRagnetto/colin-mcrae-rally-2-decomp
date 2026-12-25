/* car_place_wheels - Places and turns the four wheels of every car in the picture: steering, spin, suspension height, and narrower wheels on certain tyres. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V3;
typedef struct { s16 x, y, z; } S3;
typedef struct { u8 pad0[0x48]; u8 mtx[0x6D]; u8 on; } Obj;
typedef struct { V3 pos, ang; } Wheel;
typedef struct { u8 pad0[0x2A4]; V3 pos; u8 pad2B0[0xCC]; V3 w[4]; u8 pad3AC[0x334]; Obj *obj[4]; void *mtx; u8 pad6F4[0x3BC]; s16 hAB0, hAB2, hAB4; u8 padAB6[0x6A]; } Car;
extern s16 D_80013140[];
extern Car *D_800D7064;
extern u8 D_800DE5B0[][4];
extern Wheel D_800DE5E8[][4];
extern s16 D_800DE82C[];
extern s16 D_800DE868;
void math_rotate_vector_inverse(V3 *, V3 *, void *);
s32 math_mul_fixed(s32, s32);
void math_scale_vector(V3 *, V3 *, s32);
s32 math_dot_product(V3 *, V3 *);
u8 race_get_view_count(void);
u8 race_has_rival_cars(void);
void math_get_matrix_position(V3 *, void *);
void func_8002E2A8(V3 *, void *);
void math_set_matrix_x_axis(V3 *, void *);
void math_set_matrix_z_axis(V3 *, void *);
void math_set_matrix_y_axis(V3 *, void *);
void car_set_tyre_picture(s32, Obj *, s32, s32);
void math_rotate_axes(V3 *, S3 *);
u8 car_has_narrow_tyres(Car *);
#define SUB(o, a, b) (o)->x = (a)->x - (b)->x; (o)->y = (a)->y - (b)->y; (o)->z = (a)->z - (b)->z
#define SET(o, a, b, c) (o).x = a; (o).y = b; (o).z = c
#define SIN(a) (D_80013140[(a) & 0xFFF] << 2)
#define COS(a) (D_80013140[((a) + 0x400) & 0xFFF] << 2)
#define DEG(v) ((v) / 360 >> 4)
#define FLIP m[0].x = -m[0].x; m[0].z = -m[0].z; m[1].x = -m[1].x; m[1].z = -m[1].z; m[2].x = -m[2].x; m[2].z = -m[2].z

void car_place_wheels(Obj *view) {
    V3 m[3];
    V3 eye, loc, rel, d;
    S3 r;
    V3 ang, dir;
    s32 p, n;
    Car *car;
    s32 w, i, k, s, c; 
    s16 a;
    u8 f;

    math_get_matrix_position(&eye, view->mtx);
    n = D_800DE868;
    while (--n >= 0) {
        p = D_800DE82C[n];
        car = &D_800D7064[p];
        if (race_has_rival_cars() || race_get_view_count() >= 2) {
            if (car->obj[0]->on) {
                for (w = 0; w < 4; w += 2) {
                    ang = D_800DE5E8[p][w].ang;
                    c = COS(a = DEG(ang.z)); s = SIN(a); SET(m[0], c, s, 0);
                    SET(m[1], -s, c, 0);
                    SET(m[2], 0, 0, 0x10000);
                    if (w < 2 && car->hAB0 != 0) {
                        c = COS(a = DEG(ang.y)); s = SIN(a);
                        m[0].z = math_mul_fixed(m[0].x, -s);
                        m[0].x = math_mul_fixed(m[0].x, c);
                        m[1].z = math_mul_fixed(m[1].x, -s);
                        m[1].x = math_mul_fixed(m[1].x, c);
                        SET(m[2], s, 0, c);
                    } else {
                        SET(m[2], 0, 0, 0x10000);
                    }
                    if (car_has_narrow_tyres(car)) math_scale_vector(&m[2], &m[2], 0x9999);
                    if (D_800DE5B0[p][w]) {
                        FLIP;
                    }
                    math_set_matrix_x_axis(&m[0], car->obj[w]->mtx);
                    math_set_matrix_y_axis(&m[1], car->obj[w]->mtx);
                    math_set_matrix_z_axis(&m[2], car->obj[w]->mtx);
                    func_8002E2A8(&D_800DE5E8[p][w].pos, car->obj[w]->mtx);
                    FLIP;
                    math_set_matrix_x_axis(&m[0], car->obj[w + 1]->mtx);
                    math_set_matrix_y_axis(&m[1], car->obj[w + 1]->mtx);
                    math_set_matrix_z_axis(&m[2], car->obj[w + 1]->mtx);
                    func_8002E2A8(&D_800DE5E8[p][w + 1].pos, car->obj[w + 1]->mtx);
                    car_set_tyre_picture(n, car->obj[w], w, 0);
                    car_set_tyre_picture(n, car->obj[w + 1], w + 1, 0);
                }
            }
        } else {
            SUB(&rel, &eye, &car->pos);
            math_rotate_vector_inverse(&loc, &rel, car->mtx);
            dir.x = SIN(car->hAB4);
            dir.y = 0;
            dir.z = COS(car->hAB4);
            for (w = 0; w < 4; w++) {
                SUB(&d, &car->w[w], &loc);
                f = D_800DE5B0[p][w];
                k = math_dot_product(&d, &dir);
                if ((k >= 0 && w == 0) || (d.z >= 0 && w == 2)) {
                    f = 0;
                    car_set_tyre_picture(n, car->obj[w], w, 1);
                } else if ((k < 0 && w == 1) || (d.z < 0 && w == 3)) {
                    f = 1;
                    car_set_tyre_picture(n, car->obj[w], w, 1);
                } else {
                    car_set_tyre_picture(n, car->obj[w], w, 0);
                }
                ang = D_800DE5E8[p][w].ang;
                if (f) {
                    r.x = DEG(-ang.x);
                    r.y = DEG(ang.y + 0xB40000);
                    r.z = DEG(-ang.z);
                } else {
                    r.x = DEG(ang.x);
                    r.y = DEG(ang.y);
                    r.z = DEG(ang.z);
                }
                SET(m[0], 0x10000, 0, 0);
                SET(m[1], 0, 0x10000, 0);
                SET(m[2], 0, 0, 0x10000);
                math_rotate_axes(m, &r);
                if (w / 2 * 2 == w - 1) {
                    c = COS(0x1C);
                    s = SIN(0x1C);
                } else {
                    c = COS(-0x1D);
                    s = SIN(-0x1D);
                }
                for (i = 0; i < 3; i++) {
                    (m + i)->x = (m + i)->x;
                    (m + i)->y = math_mul_fixed((m + i)->y, c) - math_mul_fixed((m + i)->z, s);
                    (m + i)->z = math_mul_fixed((m + i)->y, s) + math_mul_fixed((m + i)->z, c);
                }
                if (car_has_narrow_tyres(car)) math_scale_vector(&m[2], &m[2], 0x9999);
                math_set_matrix_x_axis(&m[0], car->obj[w]->mtx);
                math_set_matrix_y_axis(&m[1], car->obj[w]->mtx);
                math_set_matrix_z_axis(&m[2], car->obj[w]->mtx);
                func_8002E2A8(&D_800DE5E8[p][w].pos, car->obj[w]->mtx);
            }
        }
    }
}
