/* menu_open_options - When the options menu opens, shows the bonus cheats entry only if at least one cheat is unlocked or one of the secret names that open them is active. */
typedef int s32; typedef unsigned int u32; typedef unsigned char u8;
typedef struct { s32 x; u32 lo : 16; u32 a : 1; u32 b : 1; u32 hi : 14; } Item;
void menu_set_active_pad(s32);
u8 save_is_cheat_unlocked(s32);
u8 save_is_secret_name_active(s32);
Item *menu_find_line_by_tag(s32, s32);

void menu_open_options(s32 arg0) {
    menu_set_active_pad(0);
    if (save_is_cheat_unlocked(7) || save_is_cheat_unlocked(1) || save_is_cheat_unlocked(2) || save_is_cheat_unlocked(3) ||
        save_is_cheat_unlocked(4) || save_is_cheat_unlocked(5) || save_is_cheat_unlocked(6) || save_is_cheat_unlocked(0) ||
        save_is_secret_name_active(4) || save_is_secret_name_active(5) || save_is_secret_name_active(6) || save_is_secret_name_active(7) ||
        save_is_secret_name_active(8) || save_is_secret_name_active(9) || save_is_secret_name_active(10) || save_is_secret_name_active(11)) {
        menu_find_line_by_tag(arg0, 0x3E8)->a = 1;
        menu_find_line_by_tag(arg0, 0x3E8)->b = 1;
    } else {
        menu_find_line_by_tag(arg0, 0x3E8)->a = 0;
        menu_find_line_by_tag(arg0, 0x3E8)->b = 0;
    }
}
