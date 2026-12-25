/* cam_aim_trackside_at_car - Works out where a trackside camera should look and how much to zoom, leading the aim when the car slides and zooming by its distance. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } Vec;
typedef struct { u8 pad[0x28]; Vec pos; u8 pad34[0xC]; s32 unk40, unk44; u8 pad48[0xC]; s32 unk54; u8 pad58[0x14]; } Obj;
extern s32 D_800DADC4[];
extern Vec D_800DAE54[];
extern Vec D_800DAE84[];
extern s32 D_800DAEB4[];
extern Obj *D_800DAEC4;
void math_get_matrix_position(void *, void *);
void *car_get(s32);
void cam_get_slide_offset(Vec *, u8 *, void *, void *);
void math_scale_vector(Vec *, Vec *, s32);
s32 math_get_vector_length(Vec *);
s32 math_div_fixed(s32, s32);
s32 math_mul_fixed(s32, s32);

void cam_aim_trackside_at_car(u8 *arg0, void *arg1) {
    Vec d;
    Vec t;
    Vec *a;
    Vec *b;
    Obj *o;
    s32 r;
    s32 i;

    i = arg0[0];
    o = &D_800DAEC4[D_800DAEB4[i]];
    a = &D_800DAE54[i];
    b = &D_800DAE84[i];
    cam_get_slide_offset(&t, arg0, car_get(arg0[2]), arg1);
    math_scale_vector(b, b, 0xE666);
    math_scale_vector(&t, &t, 0x1999);
    b->x += t.x;
    b->y += t.y;
    b->z += t.z;
    math_get_matrix_position(a, arg1);
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
    d.x = a->x - o->pos.x;
    d.y = a->y - o->pos.y;
    d.z = a->z - o->pos.z;
    r = math_div_fixed(math_get_vector_length(&d), o->unk40);
    D_800DADC4[i] = math_mul_fixed(r, o->unk44) + math_mul_fixed(0x10000 - r, o->unk54);
}
