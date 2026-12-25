/* menu_close_cheats_page - When the bonus cheats page is left, switches each of the eight cheats on or off as chosen, or puts back the earlier choices if the player cancelled. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 unk0[0x13]; u8 flag; } Entry; /* 0x14 */
typedef struct { u8 pad[8]; Entry e[8]; } Obj;
void race_set_cheat_switch(s32, u8);
void race_restore_cheat_switches(Obj *, u8);

void menu_close_cheats_page(Obj *arg0, u8 arg1) {
    s32 i;

    if (arg1 != 0) {
        race_restore_cheat_switches(arg0, arg1);
        return;
    }
    for (i = 0; i < 8;) {
        u8 f = arg0->e[i].flag;
        race_set_cheat_switch(i++, f);
    }
}
