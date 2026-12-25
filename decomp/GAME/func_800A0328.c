/* cam_handle_look_back - Switches to the backward view while the look-back button is held, and returns to the player's own view when it is released. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 kind, p[7]; } S;
typedef struct { s32 n; S *s; } L;
typedef struct { u8 p[0xABA]; u8 id; } G;
extern u16 D_800D704C;
extern u16 D_800D704E;
extern u16 D_800D705C;
extern G *D_800DE430;
extern s32 D_800DE434;
extern s32 D_800DE438;
extern s32 D_800DE43C;
s32 race_get_player_count(void);
s8 ai_get_computer_driver(u8);
s32 cam_get_player_view(u8);
u8 race_get_current_turn(void);
u32 race_get_player_setup(void);
L *race_get_state_table(void);
s32 cam_get_view_kind(u8);
u8 cam_get_watched_car(u8);
u8 cam_is_view_available(u8, s32);
void cam_change_view(u8, s32, s32, u8, s32);
void race_get_knockout_pair(s32 *, s32 *);

void cam_handle_look_back(s32 arg0, s32 arg1) {
    if (race_get_state_table()->s[arg1].kind == 5 || race_get_state_table()->s[arg1].kind == 6) {
        if (!(arg0 & (D_800D704C | D_800D704E)) || D_800D705C != 0x40) {
            if (arg0 & D_800D705C) {
                if (cam_get_view_kind(arg1) != 0xA) {
                    cam_change_view(D_800DE430->id, 0xA, 0xFFFF, cam_get_watched_car(D_800DE430->id), 0);
                }
            }
        }
        if (!(arg0 & D_800D705C)) {
            if (cam_get_view_kind(D_800DE430->id) == 0xA) {
                switch (race_get_player_setup()) {
                case 4:
                    D_800DE434 = race_get_current_turn() + arg1;
                    break;
                case 0:
                case 1:
                    D_800DE434 = arg1;
                    break;
                case 2:
                    race_get_knockout_pair(&D_800DE438, &D_800DE43C);
                    D_800DE434 = ai_get_computer_driver(D_800DE438) == -1 ? D_800DE438 : D_800DE43C;
                    break;
                case 3:
                    if (arg1 == 0) {
                        race_get_knockout_pair(&D_800DE434, &D_800DE43C);
                    } else {
                        race_get_knockout_pair(&D_800DE438, &D_800DE434);
                    }
                    break;
                }
                race_get_player_count();
                if (cam_is_view_available(D_800DE430->id, cam_get_player_view(D_800DE434))) {
                    cam_change_view(D_800DE430->id, cam_get_player_view(D_800DE434), 0xFFFF, cam_get_watched_car(D_800DE430->id), 0);
                } else {
                    cam_change_view(D_800DE430->id, 4, 0xFFFF, cam_get_watched_car(D_800DE430->id), 0);
                }
            }
        }
    }
}
