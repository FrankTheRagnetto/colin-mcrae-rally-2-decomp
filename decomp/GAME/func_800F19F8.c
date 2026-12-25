/* gfx_launch_random_firework - Launches a firework from one of the four launching spots, in a random, mostly upward direction and at a random speed. */
typedef short s16; typedef int s32;
typedef struct { s32 x, y, z; } V;
extern s16 D_80013140[];
extern V D_800DB7D4[];
s32 rand(void);
s32 math_mul_fixed(s32, s32);
void math_scale_vector(V *, V *, s32);
s32 math_vector_length(V *);
void math_divide_vector(V *, V *, s32);
void gfx_launch_firework(V *, V *, s32);

void gfx_launch_random_firework(void) {
    V a;
    V *p;
    s16 ang;

    ang = (math_mul_fixed((rand() & 0x7FFF) * 2, 0x01680000) / 360) >> 4;
    p = &D_800DB7D4[rand() % 4];
    a.x = D_80013140[ang & 0xFFF] * 4;
    a.y = 0;
    a.z = D_80013140[(ang + 0x400) & 0xFFF] * 4;
    math_scale_vector(&a, &a, (rand() & 0x7FFF) * 2);
    a.y = 0x40000;
    math_divide_vector(&a, &a, math_vector_length(&a));
    math_scale_vector(&a, &a, math_mul_fixed(0x10000, (rand() & 0x7FFF) * 2) + 0x18000);
    gfx_launch_firework(p, &a, 0);
}
