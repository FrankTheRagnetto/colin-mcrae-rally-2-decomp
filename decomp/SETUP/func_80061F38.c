/* menu_can_change_setup_item - Tells whether a set-up item can be changed: enough service time is left, or the time for it was already paid. */
typedef unsigned char u8; typedef int s32;
extern s32 D_80075D0C[];
extern u8 D_80078CB4[][7];
s32 menu_get_service_time_left(s32);

s32 menu_can_change_setup_item(s32 arg0, s32 arg1) {
    if (menu_get_service_time_left(arg0) >= D_80075D0C[arg1]) {
        return 1;
    }
    return D_80078CB4[arg0][arg1] != 0;
}
