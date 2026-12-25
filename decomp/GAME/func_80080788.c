/* car_place_at_start - Puts a car on the start line facing the right way, loads its physical figures and settles it on the ground. */
typedef int s32; typedef unsigned char u8;
void gfx_set_node_rotation(s32, s32);
void gfx_set_node_position(s32, s32);
void *car_get(s32);
void car_init_specs(void *, s32, s32, s32, s32, u8);
void car_place_on_ground(void *);

void car_place_at_start(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, u8 arg6) {
    gfx_set_node_rotation(arg0, arg4);
    gfx_set_node_rotation(arg1, arg4);
    gfx_set_node_position(arg0, arg5);
    gfx_set_node_position(arg1, arg5);
    car_init_specs(car_get(arg2), arg0, arg3, arg5, arg2, arg6);
    car_place_on_ground(car_get(arg2));
}
