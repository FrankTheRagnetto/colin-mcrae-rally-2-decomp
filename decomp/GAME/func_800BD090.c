/* gfx_store_light_ground_direction - Notes which way the main light points along the ground, reversed, and a number that grows as the light gets lower; nothing in the code we have uses either. (a best reading, not sure) */
typedef int s32;
typedef struct { s32 x, y, z; } Vec;
extern Vec D_800D731C;
extern s32 D_800D7328;
s32 math_vector_length();
void math_divide_vector();
s32 math_mul_fixed();

void gfx_store_light_ground_direction(Vec *arg0) {
    s32 n;

    D_800D731C = *arg0;
    D_800D731C.y = 0;
    n = math_vector_length(&D_800D731C);
    if (n > 0) {
        math_divide_vector(&D_800D731C, &D_800D731C, -n);
    }
    D_800D7328 = math_mul_fixed(0x10000 - arg0->y, 0x20000);
}
