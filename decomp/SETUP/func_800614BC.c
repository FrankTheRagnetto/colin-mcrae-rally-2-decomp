/* menu_load_car_setups - On entering the service area, copies the four stored car set-ups twice, one as the original and one to edit, and clears the marks of what was changed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 f[7]; } R;
extern R D_80078C74[];
extern R D_80078C94[];
extern u8 D_80078CB4[];
R *car_get_player_setup(s32);

void menu_load_car_setups(void) {
    s32 i, j;
    R *s;

    for (i = 0; i < 4; i++) {
        s = car_get_player_setup(i);
        D_80078C74[i].f[4] = s->f[4];
        D_80078C74[i].f[5] = s->f[5];
        D_80078C74[i].f[1] = s->f[1];
        D_80078C74[i].f[6] = s->f[6];
        D_80078C74[i].f[3] = s->f[3];
        D_80078C74[i].f[2] = s->f[2];
        D_80078C74[i].f[0] = s->f[0];
        D_80078C94[i].f[4] = D_80078C74[i].f[4];
        D_80078C94[i].f[5] = D_80078C74[i].f[5];
        D_80078C94[i].f[1] = D_80078C74[i].f[1];
        D_80078C94[i].f[6] = D_80078C74[i].f[6];
        D_80078C94[i].f[3] = D_80078C74[i].f[3];
        D_80078C94[i].f[2] = D_80078C74[i].f[2];
        D_80078C94[i].f[0] = D_80078C74[i].f[0];
        for (j = 0; j < 7; j++) {
            D_80078CB4[j + i * 7] = 0;
        }
    }
}
