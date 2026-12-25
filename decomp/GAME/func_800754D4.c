/* car_check_one_sided_wall - Tells whether a car is close enough to a wall that is solid from one side only; coming from the back it is let through. */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 x, y, z, w; } V4;
typedef struct { u8 a[0x2B0]; V3 pos; } Car;
extern Car *D_800DA5B8;
extern u8 D_800DA5C4;
extern s32 D_800DA5F0;
extern s32 D_800DA5F4;
extern s32 D_800DA600;
extern V3 D_800DA60C;
extern V3 D_800DA62C;
s32 math_dot_product();
s32 math_mul_fixed(s32, s32);

s32 car_check_one_sided_wall(void) {
    V4 d;
    s32 side;
    s32 t;

    d.x = D_800DA60C.x - D_800DA5B8->pos.x;
    d.y = D_800DA60C.y - D_800DA5B8->pos.y;
    d.z = D_800DA60C.z - D_800DA5B8->pos.z;
    side = math_dot_product(&D_800DA62C, &d);
    if (side > 0)
        return 0;
    t = math_mul_fixed(D_800DA5F0, D_800DA62C.x) + math_mul_fixed(D_800DA5F4, D_800DA62C.z);
    if ((t >= 0 && D_800DA600 < t) || (t < 0 && D_800DA600 < -t))
        return 0;
    if (side >= 0)
        D_800DA5C4 = 1;
    else
        D_800DA5C4 = 0;
    return 1;
}
