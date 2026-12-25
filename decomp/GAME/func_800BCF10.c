/* gfx_update_car_shadow - Works out where one car's shadow falls for this frame: finds the ground point below the car, then places the wheel patches and the main shadow. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { u8 v[8]; } Col;
typedef struct { u8 pad[0x104]; s16 n; u8 done; u8 on; } Item;
typedef struct {
    u8 p0[0x244]; Vec pos; u8 p1[0x2A4 - 0x250]; Vec org; u8 p2[0x448 - 0x2B0];
    Vec dir; u8 p3[0x890 - 0x454]; s32 h; u8 p4[0xABA - 0x894]; s8 id; u8 p5[0xAF2 - 0xABB]; u8 flag;
} Car;
extern Item *D_800D729C;
extern Vec D_800E190C;
void sys_fill_memory(void *, s32, s32);
s32 math_mul_fixed(s32, s32);
s32 math_dot_product(Vec *, Vec *);
void math_scale_vector(Vec *, Vec *, s32);

void gfx_update_car_shadow(Car *c) {
    Col a, b;
    s32 pad[12];
    Item *it = &D_800D729C[c->id];
    s32 d;

    sys_fill_memory(&b, 0, 8);
    if (c->flag != 0) {
        d = math_mul_fixed(c->h - c->org.y, c->dir.y);
    } else {
        D_800E190C = c->pos;
        D_800E190C.y = c->h;
        D_800E190C.x -= c->org.x;
        D_800E190C.y -= c->org.y;
        D_800E190C.z -= c->org.z;
        d = math_dot_product(&D_800E190C, &c->dir);
    }
    math_scale_vector(&D_800E190C, &c->dir, d);
    D_800E190C.x += c->org.x;
    D_800E190C.y += c->org.y;
    D_800E190C.z += c->org.z;
    if (it->on != 0) {
        gfx_place_wheel_shadows(c);
    }
    gfx_fit_car_shadow(c, it);
    if (it->done != 0) {
        it->n = 4;
    }
}
