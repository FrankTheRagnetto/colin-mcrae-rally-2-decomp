/* menu_apply_vibration_option - Saves the vibration on/off choice for the player who paused and goes back to the main pause menu. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad[0x13]; u8 unk13; } Item;
typedef struct { u8 pad[8]; Item items[1]; } Menu;
typedef struct { s32 unk0; u32 lo : 3; u32 flag : 1; u32 hi : 28; } Obj;
extern u8 D_800D6B78;
extern u8 D_800D91AC[];
Obj *pad_get_settings(s32);
void menu_request_page();
s32 menu_find_line_index();

void menu_apply_vibration_option(Menu *arg0) {
    Obj *o;

    o = pad_get_settings(D_800D6B78);
    o->flag = arg0->items[menu_find_line_index(arg0, 0)].unk13;
    menu_request_page(D_800D91AC);
}
