/* menu_open_profile_choice - Prepares the screen where each player picks a driver profile: undoes the previous player's choice when coming back, and lists the profiles already in memory that nobody is using. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 *str; u32 a : 16, b : 1, c : 1, d : 14; u8 p[12]; } I;
typedef struct { u8 p[7]; s8 n; u8 q[8]; I it[8]; } M;
extern u8 D_80098834;
extern u8 D_8009AE90[][0x28];
extern s32 D_8009AF50;
extern u8 D_8009B588;
s32 race_get_player_count(void);
u8 save_is_player_guest(u8);
u8 *text_get_string(s32);
s32 save_count_free_profiles(void);
s32 save_get_free_profile_name(s32);
void sprintf(u8 *, u8 *, s32);
void race_enter_human_player(u8, u8);
void save_reset_player_profile(s32);
void save_detach_player_profile(s32);
void save_request_card_check(void);
void menu_set_profile_screen_player(s32);
u8 menu_get_players_left(void);
void menu_set_active_pad(s32);
static inline s32 last(void) { return race_get_player_count() - 1; }
static inline s32 lastu(void) { return (u8)race_get_player_count() - 1; }

void menu_open_profile_choice(M *arg0, u8 arg1) {
    s32 i;

    if (arg1) {
        if (save_is_player_guest(last() - D_8009B588) || D_80098834 != 0) {
            if (save_is_player_guest(last() - D_8009B588)) {
                D_8009AF50--;
                race_enter_human_player(last() - D_8009B588, 0);
            }
            save_reset_player_profile(lastu() - D_8009B588);
            save_detach_player_profile(lastu() - D_8009B588);
        } else {
            save_detach_player_profile(lastu() - D_8009B588);
        }
        D_8009B588++;
    }
    D_80098834 = 0;
    menu_set_profile_screen_player((u8)race_get_player_count() - menu_get_players_left() + 1);
    menu_set_active_pad((u8)race_get_player_count() - menu_get_players_left());
    save_request_card_check();
    for (i = 0; i < 4; i++) {
        if (i < save_count_free_profiles()) {
            sprintf(D_8009AE90[i], text_get_string(0x167), save_get_free_profile_name(i));
            arg0->it[i + 3].str = D_8009AE90[i];
            arg0->it[i + 3].b = 1;
            arg0->it[i + 3].c = 1;
        } else {
            arg0->it[i + 3].b = 0;
            arg0->it[i + 3].c = 0;
        }
    }
    if (save_count_free_profiles() > 0) arg0->n = 3;
    else arg0->n = 2;
}
