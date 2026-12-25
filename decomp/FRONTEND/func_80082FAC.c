/* save_autosave_settings - Saves the game settings file by itself on the way back to the menus, after something new has been unlocked. */
typedef int s32; typedef unsigned char u8;
extern u8 D_80054B6C[];
extern u8 D_8005B474[];
extern u8 D_8005B480[];
extern u8 D_8005B490[];
extern u8 D_8005B498[];
extern u8 D_8005B4B8[];
extern u8 D_8005B4D0[];
s32 *save_get_settings_block(void);
s32 menu_get_active_pad(void);
s32 rand(void);
void sprintf();
void puts(u8 *);
void save_confirm_and_save_file(u8 *, s32, s32 *, s32, s32, u8 *, s32, s32);

void save_autosave_settings(void) {
    u8 name[0x20];
    u8 title[0x20];
    s32 *p = save_get_settings_block();
    s32 icon = menu_get_active_pad();

    p[0] = 0x426C15B2;
    p[1] = 0x13A8;
    p[2] = ((rand() << 20) ^ (rand() << 10) ^ rand()) | 0xAA000000;
    p[3] = ((rand() << 20) ^ (rand() << 10) ^ rand()) | 0x69000000;
    p[0x13A0 / 4] = ~p[2];
    p[0x13A4 / 4] = ~p[3];
    sprintf(D_80054B6C, D_8005B498, 0x13A8);
    puts(D_80054B6C);
    sprintf(name, D_8005B474, D_8005B480);
    sprintf(title, D_8005B4B8, D_8005B4D0);
    save_confirm_and_save_file(name, -1, p, 0, 0x13A8, title, icon, 0);
    puts(D_8005B490);
}
