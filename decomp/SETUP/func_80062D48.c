/* menu_animate_service_cars - Each frame turns the car in the service area towards the view of the chosen part, starting slowly, and moves the pointers with it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s16 x, y, z, w; } SV;
typedef struct { s32 f0, f4, f8; s32 p[4]; } Ent;
extern u8 D_80075D3C[];
extern Ent D_80078F30[];
extern SV D_800791B0[];
extern SV D_800791D0[];
extern SV D_800791F0[];
extern SV D_80079210[];
extern s32 D_80079230[];
extern u32 D_80079240;
u8 race_get_player_count(void);
s32 sys_get_clock_hundredths(void);

void menu_animate_service_cars(void) {
    s32 now = sys_get_clock_hundredths();
    s32 i, t;

    for (i = 0; i < race_get_player_count(); i++) {
        if (D_80075D3C[i] != 0 && (u32)(now - D_80079230[i]) > D_80079240) {
            D_80075D3C[i] = 0;
        }
        if (D_80075D3C[i] != 0) {
            t = (u32)((now - D_80079230[i]) * 100) / D_80079240;
            t = t * t / 100;
            D_800791F0[i].x = D_800791D0[i].x + D_80079210[i].x * t / 100;
            D_800791F0[i].y = D_800791D0[i].y + D_80079210[i].y * t / 100;
            D_800791F0[i].z = D_800791D0[i].z + D_80079210[i].z * t / 100;
            menu_move_part_pointers(i, 0, t);
        } else {
            D_800791F0[i].x = D_800791B0[i].x;
            D_800791F0[i].y = D_800791B0[i].y;
            D_800791F0[i].z = D_800791B0[i].z;
            menu_move_part_pointers(i, 1, 0);
        }
        gfx_set_node_rotation(D_80078F30[i].f8, &D_800791F0[i]);
        car_place_shown_wheels(i);
        car_tilt_shown_body(i);
    }
}
