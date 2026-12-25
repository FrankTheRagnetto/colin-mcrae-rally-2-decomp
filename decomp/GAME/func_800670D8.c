/* menu_load_vibration_option - When the controller page of the pause menu opens, sets its switch to show whether vibration is on for the player who paused. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
typedef struct { s32 unk0; s32 flags; } Info;
typedef struct { s8 unk0[0x13]; s8 flag; } Entry; /* 0x14 */
typedef struct { s8 pad[8]; Entry e[1]; } Obj;
extern u8 D_800D6B78;
Info *pad_get_settings(s32);
s32 menu_find_line_index(Obj *, s32);

void menu_load_vibration_option(Obj *arg0) {
    if (pad_get_settings(D_800D6B78)->flags & 8) {
        arg0->e[menu_find_line_index(arg0, 0)].flag = 1;
        return;
    }
    arg0->e[menu_find_line_index(arg0, 0)].flag = 0;
}
