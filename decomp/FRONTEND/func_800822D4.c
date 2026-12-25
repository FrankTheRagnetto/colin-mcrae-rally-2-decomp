/* menu_type_long_name - Handles a letter picked on the long name screen: adds, deletes or confirms; if the name is one of the secret ones it switches that cheat on or off, throws the profile away and goes back. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 f0; s16 f4; u8 f6, f7; s16 f8; u8 fA, fB; s32 fC, f10; } I;
typedef struct { u8 p[7]; s8 n; u8 q[8]; I it[3]; } M;
extern s8 D_80054B6C[];
extern s8 D_80098800[];
extern s8 D_8009880C[];
extern s8 D_80098818[];
extern s8 D_8009AF45;
extern s32 D_8009AF50;
extern s8 D_8009B500[];
extern u8 D_8009B588;
s8 *save_get_player_typed_name(u8);
u8 save_is_player_guest(u8);
s32 strlen(s8 *);
void strcpy(s8 *, s8 *);
void menu_request_page(void *);
void menu_play_sound(s32);
void race_enter_human_player(u8, u8);
void save_reset_player_profile(s32);
void save_set_player_typed_name(u8, s8 *);
void save_detach_player_profile(s32);
u8 save_check_secret_name(s32, u8 *);
u8 menu_is_profile_editing(void);
s32 menu_get_edited_player(void);
void *menu_get_driver_select_page(void);
void *menu_get_driver_birthday_page(void);
void *menu_get_drivers_page(void);

void menu_type_long_name(M *arg0) {
    u8 flag;
    s32 len;
    s8 c;
    s8 *t;

    strcpy(D_80054B6C, save_get_player_typed_name(menu_get_edited_player()));
    len = strlen(D_80054B6C);
    if (arg0->it[arg0->n].f8 == 2) {
        c = D_80098818[arg0->it[2].fB];
        if (c == 0x3C) {
            if (D_80054B6C[0] != 0) {
                D_80054B6C[strlen(D_80054B6C) - 1] = 0;
                menu_play_sound(1);
            }
            goto update;
        }
        if (c == 0x5F) {
            if (save_check_secret_name(menu_get_edited_player(), &flag)) {
                if (flag) {
                    menu_play_sound(6);
                } else {
                    menu_play_sound(4);
                }
                if (save_is_player_guest(menu_get_edited_player())) {
                    D_8009AF50--;
                    race_enter_human_player(menu_get_edited_player(), 0);
                }
                save_reset_player_profile(menu_get_edited_player());
                save_detach_player_profile(menu_get_edited_player());
                D_8009B588++;
                if (menu_is_profile_editing()) {
                    menu_request_page(menu_get_drivers_page());
                } else {
                    menu_request_page(menu_get_driver_select_page());
                }
                D_8009AF45 = 0;
            } else if (len > 0) {
                menu_request_page(menu_get_driver_birthday_page());
                D_8009AF45 = 0;
            }
            return;
        }
    }
    if (len < 43) {
        switch (arg0->it[arg0->n].f8) {
        case 0:
            t = D_80098800;
            break;
        case 1:
            t = D_8009880C;
            break;
        case 2:
            t = D_80098818;
            break;
        }
        D_80054B6C[len] = t[arg0->it[arg0->n].fB];
        D_80054B6C[len + 1] = 0;
        menu_play_sound(0);
    } else {
        menu_play_sound(4);
    }
update:
    save_set_player_typed_name(menu_get_edited_player(), D_80054B6C);
    strcpy(D_8009B500, D_80054B6C);
}
