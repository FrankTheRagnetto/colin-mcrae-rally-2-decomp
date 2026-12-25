/* menu_is_setup_item_changed - Tells whether a player has already paid the time to change a given set-up item in this service. */
typedef unsigned char u8; typedef int s32;
extern u8 D_80078CB4[][7];

u8 menu_is_setup_item_changed(s32 arg0, s32 arg1) {
    return D_80078CB4[arg0][arg1];
}
