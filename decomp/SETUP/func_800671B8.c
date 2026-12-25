/* menu_start_setup_animations - Starts the short opening movements of the set-up screens that have not begun yet; two of them wait until the first one is finished. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
s32 menu_get_effect_state(s32);
void menu_start_effect(s32, s32, s32);

void menu_start_setup_animations(void) {
    if (menu_get_effect_state(2) == 0) {
        menu_start_effect(2, 0x28, 0);
    }
    if (menu_get_effect_state(6) == 0) {
        menu_start_effect(6, 0xF, 0);
    }
    if (menu_get_effect_state(7) == 0) {
        menu_start_effect(7, 0xF, 0);
    }
    if (menu_get_effect_state(4) == 0) {
        menu_start_effect(4, 0x1E, 0);
    }
    if (menu_get_effect_state(5) == 0) {
        menu_start_effect(5, 0x1E, 1);
    }
    if (menu_get_effect_state(0) == 0) {
        menu_start_effect(0, 0x14, 1);
    } else if (menu_get_effect_state(0) == 2) {
        if (menu_get_effect_state(1) == 0) {
            menu_start_effect(1, 0x14, 0);
        }
        if (menu_get_effect_state(3) == 0) {
            menu_start_effect(3, 0x14, 0);
        }
    }
}

