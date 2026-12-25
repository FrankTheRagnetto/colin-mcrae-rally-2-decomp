/* gfx_place_wheel_shadows - Places the dark patch under each wheel, turned with the front wheels, and works out its strength: it fades as the wheel leaves the ground or the car leans over. Patches grow with the big-wheel cheat. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { u8 p0[0xC]; s32 frame; u8 p10[0x38]; u8 m[0x30]; } Node;
typedef struct {
    Vec q[4][4];
    u8 pC0[0x34];
    s32 a[4];
    u8 p104[4];
} Rec;
typedef struct {
    u8 p0[0x244];
    Vec pos[4];
    u8 p274[0x31C - 0x274];
    Vec side;
    Vec fwd;
    Vec back;
    u8 p340[0x448 - 0x340];
    Vec n;
    u8 p454[0x6E0 - 0x454];
    Node *wheel[4];
    void *body;
    u8 p6F4[0x890 - 0x6F4];
    s32 y[4];
    u8 p8A0[0xABA - 0x8A0];
    s8 model;
} Car;
extern Rec *D_800D729C;
extern s32 *D_800E1978[];
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
s32 math_reciprocal_fixed(s32);
void math_rotate_vector(Vec *, Vec *, void *);
void math_cross_product(Vec *, Vec *, Vec *);
void math_scale_vector(Vec *, Vec *, s32);
s32 math_dot_product(Vec *, Vec *);
s32 race_is_cheat_on(s32);
void math_get_matrix_position(Vec *, void *);
void math_get_matrix_z_axis(Vec *, void *);
s32 gfx_get_scene_root(void);
s32 car_has_narrow_tyres(Car *);
#define SET(v, a, b, c) ((v)->x = (a), (v)->y = (b), (v)->z = (c))
#define ADD(o, a, b) SET(o, (a)->x + (b)->x, (a)->y + (b)->y, (a)->z + (b)->z)
#define SUB(o, a, b) SET(o, (a)->x - (b)->x, (a)->y - (b)->y, (a)->z - (b)->z)

void gfx_place_wheel_shadows(Car *car) {
    Vec t;
    Vec p;
    Vec off;
    Vec q;
    Vec u[2];
    Vec w[2];
    Rec *rec;
    Vec *v;
    s32 i, k, s;

    rec = &D_800D729C[car->model];
    k = math_dot_product(&car->fwd, &car->n);
    k -= 0xCCCC;
    if (k < 0) k = 0;
    k = math_mul_fixed(k, 0x50000);
    if (k > 0x10000) k = 0x10000;
    math_scale_vector(&off, &car->fwd, -0x5999);
    if ((u8)race_is_cheat_on(6)) math_scale_vector(&off, &off, 0x28000);
    u[1] = car->side;
    w[1] = car->back;
    math_get_matrix_z_axis(&t, car->wheel[0]->m);
    math_rotate_vector(&w[0], &t, car->body);
    math_cross_product(&u[0], &car->fwd, &w[0]);
    for (i = 0; i < 2; i++) {
        math_scale_vector(&u[i], &u[i], 0x5999);
        if ((u8)race_is_cheat_on(6)) math_scale_vector(&u[i], &u[i], 0x28000);
        math_scale_vector(&t, &car->n, math_dot_product(&u[i], &car->n));
        SUB(&u[i], &u[i], &t);
        math_scale_vector(&w[i], &w[i], *D_800E1978[car->model]);
        if ((u8)car_has_narrow_tyres(car)) math_scale_vector(&w[i], &w[i], 0x9999);
        if ((u8)race_is_cheat_on(6)) math_scale_vector(&w[i], &w[i], 0x28000);
        math_scale_vector(&t, &car->n, math_dot_product(&w[i], &car->n));
        SUB(&w[i], &w[i], &t);
    }
    for (i = 0; i < 4; i++) {
        if (car->wheel[i]->frame != gfx_get_scene_root()) {
 v = rec->q[i];
            math_get_matrix_position(&t, car->wheel[i]->m);
            math_rotate_vector(&p, &t, car->body);
            math_get_matrix_position(&t, car->body);
            ADD(&p, &p, &t);
            ADD(&p, &p, &off);
            q = car->pos[i];
            q.y = car->y[i];

            s = math_div_fixed(math_dot_product(&p, &car->n) - math_dot_product(&q, &car->n), car->n.y);
            p.y -= s;
            if (s <= 0) {
                rec->a[i] = 0x10000;
            } else {
                s = math_mul_fixed(s, math_reciprocal_fixed(0x4000));
                if (s > 0x10000) s = 0x10000;
                rec->a[i] = 0x10000 - s;
            }
            rec->a[i] = math_mul_fixed(k, rec->a[i]);
            if (i < 2) {
                ADD(&v[1], &p, &u[0]);
                ADD(&v[0], &v[1], &w[0]);
                SUB(&v[1], &v[1], &w[0]);
                SUB(&v[2], &p, &u[0]);
                ADD(&v[3], &v[2], &w[0]);
                SUB(&v[2], &v[2], &w[0]);
            } else {
                ADD(&v[1], &p, &u[1]);
                ADD(&v[0], &v[1], &w[1]);
                SUB(&v[1], &v[1], &w[1]);
                SUB(&v[2], &p, &u[1]);
                ADD(&v[3], &v[2], &w[1]);
                SUB(&v[2], &v[2], &w[1]);
            }
        }
    }
}
