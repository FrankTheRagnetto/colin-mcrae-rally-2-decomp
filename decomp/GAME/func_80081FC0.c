/* car_aim_wheels - Works out which way the front and rear wheels point this tick: the rear follows the body with a small delay, the front adds the steering angle, and damaged steering makes it wander. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { Vec r, u, f, pos; } Mtx;
typedef struct {
    u8 p0[0x2A4]; Vec x2A4; u8 p2B0[0x6C]; Vec x31C; Vec x328; u8 p334[0x30]; Vec x364, x370; u8 p37C[0x30]; Vec x3AC; u8 p3B8[0x374];
    s32 x72C; u8 p730[0x20]; s32 x750; u8 p754[0x35C]; s16 xAB0;
} Car;
typedef struct { u8 p0[0x3D8]; s32 x3D8; } Ctl;
extern s32 D_800D6EC0;
extern Car *D_800DB1CC;
extern Ctl *D_800DB1D0;
s32 math_mul_fixed(s32, s32);
void math_rotate_vector(Vec *, Vec *, Mtx *);
void func_80016300(Mtx *, Vec *, s32);
void math_cross_product(Vec *, Vec *, Vec *);
void math_scale_vector(Vec *, Vec *, s32);
void math_divide_vector(Vec *, Vec *, s32);
s32 math_dot_product(Vec *, Vec *);
s32 math_vector_length(Vec *);
#define ABS(x) ((x) < 0 ? -(x) : (x))

void car_aim_wheels(void) {
    Vec a, b;
    Mtx m;
    s16 ang;
    s32 f, g;

    ang = 0;
    if (ABS(D_800DB1CC->x72C) >= 0x28F) {
        ang = D_800DB1CC->xAB0;
        if (D_800DB1D0->x3D8 > 0) {
            g = ABS(ABS(D_800DB1CC->x2A4.x) - ABS(D_800DB1CC->x2A4.z));
            g %= 1025;
            g *= 64;
            g = math_mul_fixed(0x20000, g - 0x8000);
            if (D_800DB1CC->x72C <= 0xFFFF) {
                g = math_mul_fixed(g, D_800DB1CC->x72C);
            }
            g = math_mul_fixed(g, D_800DB1D0->x3D8);
            ang += (g / 360) >> 4;
        }
    }
    a = D_800DB1CC->x31C;
    math_scale_vector(&b, &D_800DB1CC->x328, math_dot_product(&D_800DB1CC->x3AC, &D_800DB1CC->x328));
    b.x = D_800DB1CC->x3AC.x - b.x;
    b.y = D_800DB1CC->x3AC.y - b.y;
    b.z = D_800DB1CC->x3AC.z - b.z;
    math_divide_vector(&D_800DB1CC->x3AC, &b, math_vector_length(&b));
    b.x = a.x - D_800DB1CC->x3AC.x;
    b.y = a.y - D_800DB1CC->x3AC.y;
    b.z = a.z - D_800DB1CC->x3AC.z;
    f = math_mul_fixed(math_vector_length(&b), 0x13333);
    f = math_mul_fixed(f, math_mul_fixed(math_mul_fixed(0xCCCD, D_800DB1CC->x750) + 0x3333, D_800D6EC0));
    if (f > 0xFFFF) {
        D_800DB1CC->x3AC = a;
    } else {
        math_scale_vector(&b, &b, f);
        D_800DB1CC->x3AC.x += b.x;
        D_800DB1CC->x3AC.y += b.y;
        D_800DB1CC->x3AC.z += b.z;
        math_divide_vector(&D_800DB1CC->x3AC, &D_800DB1CC->x3AC, math_vector_length(&D_800DB1CC->x3AC));
    }
    if (ang == 0) {
        D_800DB1CC->x370 = D_800DB1CC->x3AC;
    } else {
        func_80016300(&m, &D_800DB1CC->x328, ang);
        math_rotate_vector(&b, &D_800DB1CC->x3AC, &m);
        math_divide_vector(&D_800DB1CC->x370, &b, math_vector_length(&b));
    }
    math_cross_product(&D_800DB1CC->x364, &D_800DB1CC->x370, &D_800DB1CC->x328);
}
