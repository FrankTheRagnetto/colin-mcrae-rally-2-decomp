/* car_get_loose_panel_piece - Tells which piece of the car model a given loose panel is. */
typedef unsigned char u8; typedef int s32;
extern u8 D_800DA504[];
u8 car_get_loose_panel_piece(s32 arg0) {
    return D_800DA504[arg0];
}
