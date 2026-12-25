/* menu_store_car_setups - When leaving the service area, saves the edited car set-ups so the race uses them. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 f0, f1, f2, f3, f4, f5, f6; } Rec;
extern Rec D_80078C94[];
Rec *car_get_player_setup(s32);

void menu_store_car_setups(void) {
    s32 i;
    Rec *p;

    for (i = 0; i < 4; i++) {
        p = car_get_player_setup(i);
        p->f4 = D_80078C94[i].f4;
        p->f5 = D_80078C94[i].f5;
        p->f1 = D_80078C94[i].f1;
        p->f6 = D_80078C94[i].f6;
        p->f3 = D_80078C94[i].f3;
        p->f2 = D_80078C94[i].f2;
        p->f0 = D_80078C94[i].f0;
    }
}
