/* menu_run_pause - Runs the pause menu for one tick: shows camera changes live behind the camera page, reads the pausing player's pad, moves through the pages, and carries on with the race when Start is pressed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { s32 unk0; u8 pad4[3]; s8 unk7; } Menu;
typedef struct { s32 unk0, unk4, pressed; } Pad;
extern s8 D_800D6B48;
extern Menu *D_800D6B4C;
extern Menu *D_800D6B50;
extern u8 D_800D6B78;
extern V D_800D918C;
extern s16 D_800D9198;
extern s16 D_800D919A;
extern s32 D_800D919C;
extern s32 D_800D91A0;
extern s32 D_800D91A4;
extern s32 D_800D91A8;
extern Menu D_800D9ABC;
extern V D_800DA25C;
extern s32 D_800DA268;
extern s16 D_800DA26C;
extern u8 D_800DA26E;
s32 math_mul_fixed(s32, s32);
s16 snd_get_music_volume(void);
void save_set_player_camera_view(u8, s32);
void race_get_knockout_pair(s32 *, s32 *);
void pad_update_all(void);
Pad *pad_get_state(s32);
void snd_set_disc_volume(s32);
Menu *menu_step_page(Menu *, s32);
void menu_set_allowed_controls(Menu *, u8, u8, u8, u8);
void menu_close_page(Menu *);
s32 race_get_paused_blend(void);
u8 race_get_current_turn(void);
u32 race_get_player_setup(void);
void cam_set_custom_offset(u8, V *);
void cam_get_custom_offset(V *, u8);
s16 cam_get_custom_tilt(u8);
void cam_set_custom_tilt(u8, s16);
s32 cam_get_custom_follow_time(u8);
void cam_set_custom_follow_time(u8, s32);
void cam_change_view(u8, s32, s32, u8, s32);
void cam_refresh_in_pause(u8);
void cam_apply_to_scene(u8, s32);
s32 cam_get_view_kind(u8);
u8 cam_get_watched_car(u8);
void cam_set_sway(u8, s32);
void gfx_update_screen_fade(u8, u8);
void gfx_set_fade_darkness(u8, s32, u8);
s16 car_get_count(void);

void menu_run_pause(void) {
    s32 a, b;
    s32 i;
    Pad *p;
    Menu *m;

    if (D_800D6B4C == &D_800D9ABC) {
        s32 st = cam_get_view_kind(D_800D6B78);
        if (st != 5 && st != 8) {
            cam_change_view(D_800D6B78, 5, 0xFFFF, cam_get_watched_car(D_800D6B78), 1);
            switch (race_get_player_setup()) {
            case 4:
                a = race_get_current_turn() + D_800D6B78;
                break;
            case 0:
            case 1:
                a = D_800D6B78;
                break;
            case 2:
                race_get_knockout_pair(&a, &b);
                break;
            case 3:
                if (D_800D6B78 == 0) {
                    race_get_knockout_pair(&a, &b);
                } else {
                    race_get_knockout_pair(&b, &a);
                }
                break;
            }
            save_set_player_camera_view(a, 5);
        }
        D_800D919C = cam_get_custom_follow_time(D_800D6B78);
        cam_get_custom_offset(&D_800D918C, D_800D6B78);
        D_800D9198 = cam_get_custom_tilt(D_800D6B78);
        D_800D91A0 = D_800DA268 - D_800D919C;
        D_800D919A = D_800DA26C - D_800D9198;
        D_800D91A4 = D_800DA25C.y - D_800D918C.y;
        D_800D91A8 = D_800DA25C.z - D_800D918C.z;
        D_800DA26C = D_800D9198 + math_mul_fixed(D_800D919A, 0x1999);
        D_800DA25C.x = 0;
        D_800DA25C.y = D_800D918C.y + math_mul_fixed(D_800D91A4, 0x1999);
        D_800DA25C.z = D_800D918C.z + math_mul_fixed(D_800D91A8, 0x1999);
        cam_set_custom_follow_time(D_800D6B78, D_800DA268);
        cam_set_custom_offset(D_800D6B78, &D_800DA25C);
        cam_set_custom_tilt(D_800D6B78, D_800DA26C);
    }
    if (D_800DA26E != 0) {
        cam_refresh_in_pause(D_800D6B78);
        cam_apply_to_scene(D_800D6B78, race_get_paused_blend());
        cam_set_sway(D_800D6B78, D_800D6B4C == &D_800D9ABC && D_800D6B4C->unk7 == 2);
    }
    for (i = 0; i < car_get_count(); i++) {
        gfx_update_screen_fade(i, 1);
        gfx_set_fade_darkness(i, race_get_paused_blend(), 1);
    }
    D_800D6B4C = D_800D6B50;
    pad_update_all();
    p = pad_get_state(D_800D6B78);
    if (p->pressed & 8) {
        if (D_800D6B4C != 0) {
            menu_close_page(D_800D6B4C);
        }
        cam_set_sway(D_800D6B78, 0);
        snd_set_disc_volume(math_mul_fixed((snd_get_music_volume() << 16) / 100, 0x9999));
        D_800D6B48 = 0;
        return;
    }
    if (D_800D6B4C != 0) {
        menu_set_allowed_controls(D_800D6B4C, 1, 1, 1, 1);
    }
    m = menu_step_page(D_800D6B4C, p->pressed);
    if (m != 0) {
        D_800D6B50 = m;
    }
}
