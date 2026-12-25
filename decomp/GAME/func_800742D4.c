/* car_clear_loose_panels - Empties the records of the body panels that can come loose, for all cars, before a race. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 p[0x9C]; } E;
extern E *D_800D6CAC[];
extern s32 D_800DA408;
extern s32 D_800DA414[][6];
void sys_fill_memory(void *, s32, s32);

void car_clear_loose_panels(void) {
    s32 i, j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < D_800DA408; j++) {
            sys_fill_memory(&D_800D6CAC[i][j], 0, sizeof(E));
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 6; j++) {
            D_800DA414[i][j] = 0;
        }
    }
}
