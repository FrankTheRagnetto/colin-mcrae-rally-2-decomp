/* menu_open_bonus_switches - Opens the page of the eight bonus cheats: only the ones unlocked, or opened by a secret name, can be chosen, and each switch shows whether it is on. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 lo:16; u32 on:1; u32 vis:1; u32 hi:14; u8 p4[3]; s8 sel; u8 pad[0xC]; } Row;
typedef union { Row b; u32 w; } RowU;
typedef struct { u8 p0[0x14]; Row rows[8]; } Menu;
void race_backup_cheat_switches(void);
u8 save_is_cheat_unlocked(s32);
u8 race_is_cheat_switched_on(s32);
s32 save_is_secret_name_active(s32);

void menu_open_bonus_switches(Menu *arg0) {
    s32 i, m, one;
    s32 r;

    race_backup_cheat_switches();
    i = 0;
    m = 0x10000;
    one = 1;
    for (; i < 8; i++) {
        arg0->rows[i].on = 0;
        arg0->rows[i].vis = 1;
        arg0->rows[i].sel = 0;
        if (i & 1) { r = i / 2 + 8; r = save_is_secret_name_active(r); } else { r = i / 2 + 4; r = save_is_secret_name_active(r); }

        if (save_is_cheat_unlocked(i) || (u8)r) {
            ((RowU *)&arg0->rows[i])->w |= m;
            if (race_is_cheat_switched_on(i)) {
                arg0->rows[i].sel = one;
            }
        }
    }
}
