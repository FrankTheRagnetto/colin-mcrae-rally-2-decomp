/* race_get_car_at_position - Tells which car is in a given place at the moment. */
typedef signed char s8; typedef int s32;
extern s8 race_order_data[];
s8 race_get_car_at_position(s32 arg0) {
    return race_order_data[arg0];
}
