/* cam_move_trackside_aim - Turns a trackside camera's aim towards the car by a limited step per tick; once it has caught the car it stays locked on it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V;
extern u8 D_800DADA4[];
extern V D_800DAE24[];
extern V D_800DAE54[];
s32 math_get_vector_length(V *);
void math_normalize_vector(V *, V *);
void math_scale_vector(V *, V *, s32);

void cam_move_trackside_aim(u8 *arg0, s32 arg1) {
    V d;
    u8 i = *arg0;

    if (D_800DADA4[i] == 0) {
        d.x = D_800DAE54[i].x - D_800DAE24[i].x;
        d.y = D_800DAE54[i].y - D_800DAE24[i].y;
        d.z = D_800DAE54[i].z - D_800DAE24[i].z;
        if (math_get_vector_length(&d) < arg1) {
            D_800DADA4[i] = 1;
        } else {
            math_normalize_vector(&d, &d);
            math_scale_vector(&d, &d, arg1);
            D_800DAE24[i].x += d.x;
            D_800DAE24[i].y += d.y;
            D_800DAE24[i].z += d.z;
        }
    }
    if (D_800DADA4[i] != 0) {
        D_800DAE24[i] = D_800DAE54[i];
    }
}
