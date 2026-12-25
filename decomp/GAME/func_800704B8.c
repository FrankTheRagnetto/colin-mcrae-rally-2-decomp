/* car_throw_off_panel - Tears a hanging body panel off the car: gives it a launch speed from the force that hit it, steers it away from the bodywork, and lets it spin about its own centre. */
typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct {
    s32 unk0; s32 mat; u8 pad8[0x14];
    V a, b, vel, d;
    union { u32 w; struct { u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 29; } b; } f;
    s32 unk50; s16 ang;
} Obj;
typedef struct { u8 pad0[0x6F0]; s32 unk6F0; } Car;
extern s16 D_80013140[];
extern Car *D_800DA540;
extern Obj *D_800DA548;
s32 math_mul_fixed(s32, s32);
void math_rotate_vector(V *, V *, s32);
void math_rotate_vector_inverse(V *, s32, s32);
void math_scale_vector(V *, V *, s32);
void math_divide_vector(V *, V *, s32);
s32 math_dot_product(V *, V *);
s32 math_vector_length(V *);

void car_throw_off_panel(s32 arg0) {
    V d, e, f, n;
    s32 dot, len;

    math_rotate_vector_inverse(&f, arg0, D_800DA540->unk6F0);
    math_scale_vector(&D_800DA548->vel, &f, 0x1999);
    if (!(D_800DA548->f.w & 0xF0)) {
        if (D_800DA548->vel.y < 0) D_800DA548->vel.y = 0;
        n.x = D_80013140[D_800DA548->ang & 0xFFF] * 4;
        n.y = D_80013140[(D_800DA548->ang + 0x400) & 0xFFF] * 4;
        n.z = 0;
        dot = math_dot_product(&D_800DA548->vel, &n);
        if (dot < 0) {
            len = math_vector_length(&D_800DA548->vel);
            math_scale_vector(&n, &n, dot);
            D_800DA548->vel.x -= n.x;
            D_800DA548->vel.y -= n.y;
            D_800DA548->vel.z -= n.z;
            math_divide_vector(&D_800DA548->vel, &D_800DA548->vel, math_vector_length(&D_800DA548->vel));
            math_scale_vector(&D_800DA548->vel, &D_800DA548->vel, math_mul_fixed(len, 0x50000));
        }
    }
    d.x = D_800DA548->a.x - D_800DA548->b.x;
    d.y = D_800DA548->a.y - D_800DA548->b.y;
    d.z = D_800DA548->a.z - D_800DA548->b.z;
    math_rotate_vector(&e, &d, D_800DA548->mat);
    e.x += D_800DA548->b.x;
    e.y += D_800DA548->b.y;
    e.z += D_800DA548->b.z;
    D_800DA548->d.x = D_800DA548->a.x - e.x;
    D_800DA548->d.y = D_800DA548->a.y - e.y;
    D_800DA548->d.z = D_800DA548->a.z - e.z;
    D_800DA548->a = D_800DA548->b;
    D_800DA548->f.b.b2 = 1;
    D_800DA548->f.b.b1 = 0;
}
