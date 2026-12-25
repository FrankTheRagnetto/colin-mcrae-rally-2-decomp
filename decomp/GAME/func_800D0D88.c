/* gfx_set_car_part_views - Marks in which players' halves of the screen five separate parts of a car are to be drawn, so that a car can be hidden from the other player's view. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0xB5]; u8 unkB5; } Part;
typedef struct { u8 pad0[0x6DC]; Part *part[5]; } Car;
Car *car_get(s32);
u8 race_is_shared_results_stage(void);
u8 cam_get_watched_car(s32);
void gfx_set_car_part_views(s32 arg0) {
    Car *p = car_get(arg0);
    s32 v;

    if (race_is_shared_results_stage()) {
        if (arg0 != cam_get_watched_car(1)) {
            v = gfx_get_car_view_mask(1, 0);
        } else {
            v = gfx_get_car_view_mask(1, 1);
        }
    } else if (arg0 == 0) {
        v = gfx_get_car_view_mask(1, 0);
    } else {
        v = gfx_get_car_view_mask(1, 1);
    }
    p->part[0]->unkB5 = v;
    p->part[1]->unkB5 = v;
    p->part[2]->unkB5 = v;
    p->part[3]->unkB5 = v;
    p->part[4]->unkB5 = v;
}

