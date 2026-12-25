/* gfx_load_car_textures - Loads the pictures painted on a car into video memory, shifting them sideways for some cars, apparently so that different cars do not overwrite each other. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
extern u8 D_800D6E8C;
extern s32 D_800D6E90;
extern s32 D_800D6E94;
extern s32 D_800D6E98[];
extern s32 D_800DB04C;
u8 race_get_game_mode(void);
u8 race_is_taking_turns(void);
u8 race_is_ghost_enabled(void);
u8 race_get_view_count(void);
u8 race_is_super_special_stage(void);
void func_80028448(s32);
void gfx_load_picture(s32, s32);
void gfx_shift_next_picture(s8, s32, s32);
void cd_rewind_pack(void);
s32 cd_take_next_pack_item(void);

#define SET(a, b, c) D_800D6E8C = a; D_800D6E90 = b; D_800D6E94 = c;

void gfx_load_car_textures(s32 arg0) {
    s32 mode, i, a, b;

    mode = race_get_game_mode();
    for (i = 0; i < 5; i++) {
        cd_take_next_pack_item();
    }
    a = cd_take_next_pack_item();
    b = cd_take_next_pack_item();
    for (i = 0; i < 4; i++) {
        D_800D6E98[i] = cd_take_next_pack_item();
    }
    D_800DB04C = a;
    SET(0, 0, 0)
    switch (mode) {
    case 5:
    case 6:
        if (arg0 == 1 || arg0 == 4) {
            SET(1, 1, 0)
        } else if (arg0 == 2 || arg0 == 5) {
            SET(1, 2, 0)
        }
        break;
    case 3:
    case 7:
        if (arg0 == 0 && race_is_ghost_enabled()) {
            SET(1, 1, 0)
        }
        break;
    default:
        if (arg0 == 0) {
            if (race_get_view_count() < 2 || race_is_taking_turns()) {
                if (race_is_super_special_stage()) {
                    SET(1, 1, 0)
                }
            } else {
                SET(1, 1, 0)
            }
        }
        break;
    }
    if (a != 0) {
        if (D_800D6E8C != 0) {
            gfx_shift_next_picture(1, D_800D6E90 << 6, D_800D6E94 << 8);
        }
        gfx_load_picture(a, 0x400);
        func_80028448(0);
    }
    if (b != 0) {
        gfx_load_picture(b, 0x400);
        func_80028448(0);
    }
    cd_rewind_pack();
}
