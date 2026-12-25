/* car_lay_aerial_on_ground - When the car is upside down, an aerial breaks off: it is laid flat on the ground at that spot and marked as lost. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 x, y, z, w; } V4;
typedef struct { V3 pos; V3 to; s32 unk18, unk1C; u8 on; } Obj;
typedef struct { V3 pos; V3 dir; s32 len; s32 unk1C; } Def;
typedef struct { u8 a[0x2A4]; s32 x, y, z; u8 b[0x6F0 - 0x2B0]; s32 mat; u8 c[0xABA - 0x6F4]; s8 idx; } Car;
extern Obj **D_800DA474;
extern Def *D_800DA4E4[];
extern Car *D_800DA540;
typedef struct { u8 a[0x47F]; u8 f[4]; } Fl;
extern Fl *D_800DA544;
void math_rotate_vector();
s32 trk_get_ground_height();
s32 math_dot_product();
void math_scale_vector();
s32 math_vector_length();
void math_divide_vector();

void car_lay_aerial_on_ground(s32 arg0) {
    V4 n;
    V4 d;
    V4 t;
    s16 a, b;
    Obj *o = &D_800DA474[D_800DA540->idx][(u8)arg0];
    Def *f = &D_800DA4E4[D_800DA540->idx][(u8)arg0];
    s32 len;

    if (o->on == 0) {
        b = 0;
        a = 0;
        math_rotate_vector(&o->pos, &f->pos, D_800DA540->mat);
        o->pos.x += D_800DA540->x;
        o->pos.y += D_800DA540->y;
        o->pos.z += D_800DA540->z;
        o->pos.y = trk_get_ground_height(&o->pos, &n, &a, &b, o->pos.y);
        math_rotate_vector(&d, &f->dir, D_800DA540->mat);
        math_scale_vector(&t, &n, math_dot_product(&d, &n));
        d.x -= t.x;
        d.y -= t.y;
        d.z -= t.z;
        len = math_vector_length(&d);
        if (len == 0) {
            d.x = 0x10000;
            d.y = 0;
            d.z = 0;
            math_scale_vector(&t, &n, math_dot_product(&d, &n));
            d.x -= t.x;
            d.y -= t.y;
            d.z -= t.z;
            math_divide_vector(&d, &d, math_vector_length(&d));
        } else {
            math_divide_vector(&d, &d, len);
        }
        math_scale_vector(&d, &d, f->len);
        o->to.x = o->pos.x + d.x;
        o->to.y = o->pos.y + d.y;
        o->to.z = o->pos.z + d.z;
        o->on = 1;
        D_800DA544->f[(u8)arg0] = 1;
    }
}
