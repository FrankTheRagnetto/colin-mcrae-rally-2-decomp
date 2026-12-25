/* menu_build_stage_end_options - Builds the choices at the end of a stage. If there is more to play it offers to go on and asks for confirmation before restarting or quitting; otherwise it offers restart and quit directly. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u32 a : 3, stage : 7, r : 22; } G;
extern G D_8004C660;
extern u8 D_800E0894[], D_800E0A64[], D_800E0C34[];
extern u8 D_800E119D, D_800E119E;
u8 race_get_player_count(void);
u8 race_is_taking_turns(void);
void menu_init_page(void *, s32, s32, s32, s32, s32, s32, s32, s32);
void menu_add_action_line(void *, s32, s16, void *, s32);
void menu_add_page_line(void *, s32, s16, void *, void *, s32);
void menu_set_page_hooks(void *, s32, s32, void *, s32);
void menu_finish_page(void *, s32);
u8 race_get_current_turn(void);
void menu_draw_choice_list(void);
void race_fade_and_continue(void);
void race_restart_through_setup(void);
void race_fade_and_restart(void);
void race_quit_from_results(void);

void menu_build_stage_end_options(u8 arg0, s32 arg1) {
    menu_init_page(D_800E0894, 0, 0, 0, arg1, 0, 1, 0, 1);
    if (arg0) {
        if (race_is_taking_turns() && race_get_current_turn() != race_get_player_count() - 1) {
            menu_add_action_line(D_800E0894, 0, 0x21, race_fade_and_continue, 0x3EA);
        } else if (D_800E119D != 0 && D_800E119E != 0 && D_8004C660.stage == 0) {
            menu_add_action_line(D_800E0894, 0, 0x80, race_fade_and_continue, -1);
        } else if (D_8004C660.stage != 5) {
            menu_add_action_line(D_800E0894, 0, 0x1F, race_fade_and_continue, -1);
        } else {
            menu_add_action_line(D_800E0894, 0, 0x95, race_fade_and_continue, -1);
        }
        menu_add_page_line(D_800E0894, 0, -1, D_800E0A64, 0, 0x3E8);
        menu_add_page_line(D_800E0894, 0, 0x2D, D_800E0C34, 0, -1);
    } else {
        menu_add_page_line(D_800E0894, 0, -1, 0, race_fade_and_restart, 0x3E8);
        if (D_8004C660.stage == 2 || D_8004C660.stage == 3) {
            menu_add_page_line(D_800E0894, 0, 0x8B, 0, race_restart_through_setup, 0x3E9);
        }
        menu_add_page_line(D_800E0894, 0, 0xA8, 0, race_quit_from_results, -1);
    }
    menu_set_page_hooks(D_800E0894, 0, 0, menu_draw_choice_list, 0);
    menu_finish_page(D_800E0894, 0);
}
