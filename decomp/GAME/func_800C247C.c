/* snd_get_distance_volume - Works out how loud a car's sound should be from its distance to the camera: full when very close, silent beyond 100 units. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { u8 pad[0x54]; } Car;
extern Car D_800DACEC[];
extern Vec D_800E1CF8;
extern Vec D_800E1D08;
extern Vec D_800E1D18;
u8 race_is_shared_results_stage(void);
Car *cam_get_follow_pose(u8);
void math_get_matrix_position(Vec *, Car *);

static inline s32 fade(s32 d) {
 if (d < 0x20000) return 0x10000;
 if (d > 0x640000) return 0;
 return 0x10000 - math_div_fixed(d - 0x20000, 0x620000);
}
static inline s32 pick(s32 a) {
    if (race_is_shared_results_stage()) return 1;
    return a;
}

s32 snd_get_distance_volume(s32 arg0, s32 arg1) {
    s32 n;
    s32 d;

    n = pick(arg1);
    math_get_matrix_position(&D_800E1CF8, cam_get_follow_pose(arg0));
    math_get_matrix_position(&D_800E1D08, &D_800DACEC[n]);
    D_800E1D18.x = D_800E1CF8.x - D_800E1D08.x;
    D_800E1D18.y = D_800E1CF8.y - D_800E1D08.y;
    D_800E1D18.z = D_800E1CF8.z - D_800E1D08.z;
    d = math_get_vector_length(&D_800E1D18);
    return fade(d);
}
