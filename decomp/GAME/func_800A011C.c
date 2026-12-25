/* cam_switch_to_next_view - When the change-view button is pressed, moves to the next camera view and, while waiting to start or driving, remembers it as that player's favourite. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad[0xABA]; u8 id; } Car;
typedef struct { u8 mode; } Inf;
typedef struct { s32 f0; Inf *p; } Gam;
extern Car *D_800DE430;
extern s32 D_800DE434, D_800DE438, D_800DE43C;
u8 race_get_player_count(void);
u8 race_get_game_mode(void);
s8 ai_get_computer_driver(u8);
void save_set_player_camera_view(u8, s32);
void race_get_knockout_pair(s32 *, s32 *);
u8 race_is_shared_results_stage(void);
u8 race_get_current_turn(void);
u32 race_get_player_setup(void);
Gam *race_get_state_table(void);
s32 cam_cycle_view(u8);

void cam_switch_to_next_view(s32 arg0) {
    s32 x;

    if (race_get_state_table()->p->mode == 8) {
        if (race_is_shared_results_stage() == 0) {
            x = cam_cycle_view(0);
        } else if (race_get_game_mode() != 2) {
            x = cam_cycle_view(1);
        }
    } else {
        x = cam_cycle_view(D_800DE430->id);
    }
    if (race_get_state_table()->p->mode == 6 || race_get_state_table()->p->mode == 5) {
        switch (race_get_player_setup()) {
        case 4:
            D_800DE434 = race_get_current_turn() + arg0;
            break;
        case 0:
        case 1:
            D_800DE434 = arg0;
            break;
        case 2:
            race_get_knockout_pair(&D_800DE438, &D_800DE43C);
            D_800DE434 = ai_get_computer_driver(D_800DE438) == -1 ? D_800DE438 : D_800DE43C;
            break;
        case 3:
            if (arg0 == 0) {
                race_get_knockout_pair(&D_800DE434, &D_800DE43C);
            } else {
                race_get_knockout_pair(&D_800DE438, &D_800DE434);
            }
            break;
        }
        if (D_800DE434 < race_get_player_count()) {
            if ((x >= 1 && x <= 3) || x == 5 || x == 4) {
                save_set_player_camera_view(D_800DE434, x);
            }
        }
    }
}
