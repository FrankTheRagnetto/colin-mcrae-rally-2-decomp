/* trk_locate_cars_on_route - Works out where every car is along the road: the nearest route point and how far past it. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
s16 car_get_count(void);
s16 *car_get_active_list(void);
s32 car_get(s32);
void trk_locate_cars_on_route(void) { s16 *t = car_get_active_list(); s32 i = car_get_count(); while (--i >= 0) trk_update_car_route_position(car_get(t[i])); }
