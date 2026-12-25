/* car_show_or_hide_in_setup - Shows one player's car in the set-up screens, with its remaining body parts and the right pictures on it, or hides it when it is another player's turn. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
typedef struct { u8 pad[0xB5]; u8 unkB5; } Obj;
typedef struct { s32 unk0; Obj *unk4; Obj *unk8; s32 pad[4]; } Entry;
extern Entry D_80078F30[];
void car_show_remaining_parts();
s8 menu_get_setup_item();
void menu_show_car_textures();

void car_show_or_hide_in_setup(s32 arg0, u8 arg1) {
    if (arg1) {
        D_80078F30[arg0].unk8->unkB5 = 0xFF;
        D_80078F30[arg0].unk4->unkB5 = 0xFF;
        car_show_remaining_parts(arg0);
        menu_show_car_textures(arg0, menu_get_setup_item(arg0, 0) < 2);
    } else {
        D_80078F30[arg0].unk8->unkB5 = 0;
        D_80078F30[arg0].unk4->unkB5 = 0;
    }
}
