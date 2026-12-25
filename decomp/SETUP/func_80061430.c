/* menu_can_repair_part - Tells whether a part can be repaired: it is damaged and there is enough service time left, or it has already been repaired. */
typedef unsigned char u8; typedef int s32;
extern s32 D_80075CDC[];
extern u8 D_80078C44[][12];
s32 menu_get_service_time_left();
s32 car_get_repair_damage_percent();

s32 menu_can_repair_part(s32 arg0, s32 arg1) {
    if (menu_get_service_time_left(arg0) >= D_80075CDC[arg1]) {
        return car_get_repair_damage_percent(arg0, arg1, 1) != 0;
    }
    return D_80078C44[arg0][arg1] != 0;
}
