/* menu_draw_championship_places - On the scene that closes a championship, writes the difficulty and then each player's name with the final place, line by line as time passes. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s16 x, y, w, h; } RC;
typedef struct {
    s16 a;
    s16 b;
    s16 w;
    s16 h;
    u8 p0[0x30];
    s32 f38;
} SC;
extern SC *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B830[];
extern u8 D_800D7198[];
extern s32 D_800D71C8;
extern RC D_800DED5C;
extern u8 D_800E11CC;
s32 text_measure_width(s32, u8 *);
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
void gfx_draw_color_box(s32 *, RC *, u8 *, s32);
s32 text_get_line_height(s32);
u8 race_get_player_count(void);
u8 race_get_difficulty(void);
u8 *race_get_player_driver_name(u8);
u8 *save_get_player_typed_name(u8);
s32 race_get_championship_place(s32);
void text_to_uppercase(u8 *);
void sprintf(u8 *, u8 *, ...);
u8 *text_get_string(s32);
s32 strlen(u8 *);
u8 menu_is_slide_running(u8 *);
s32 race_get_player_competitor_number(s32);

void menu_draw_championship_places(void) {
    s32 i, t;
    s32 x = D_80049A00->w * 30 / 640;
    s32 y = D_80049A00->h * 242 / 480;

    if (D_800D71C8 <= 0) return;
    if (D_800D71C8 > 0x4000 || !menu_is_slide_running(&D_800E11CC)) {
        sprintf(D_80054B6C, text_get_string(race_get_difficulty() + 0x8E));
        text_draw_string(2, D_80054B6C, x, y, D_800D7198, 0x11);
    }
    if (D_800D71C8 > 0x8000 || !menu_is_slide_running(&D_800E11CC)) {
        x += text_measure_width(2, D_80054B6C);
        x += D_80049A00->w * 8 / 640;
        D_800DED5C.x = x;
        D_800DED5C.y = D_80049A00->h * 242 / 480 - text_get_line_height(2) + D_80049A00->h * 4 / 480;
        D_800DED5C.w = 2;
        D_800DED5C.h = D_80049A00->h * 41 / 480;
        gfx_draw_color_box(&D_80049A00->f38, &D_800DED5C, D_800D7198, 0);
        x += D_80049A00->w * 8 / 640;
        sprintf(D_80054B6C, text_get_string(0x93));
        text_draw_string(2, D_80054B6C, x, y, D_800D7198, 0x11);
    }
    if (D_800D71C8 > 0xC000 || !menu_is_slide_running(&D_800E11CC)) {
        for (i = 0; i < race_get_player_count(); i++) {
            t = race_get_championship_place(race_get_player_competitor_number(i));
            if (strlen(save_get_player_typed_name(i)) > 0 && strlen(save_get_player_typed_name(i)) < 30) {
                sprintf(D_80054B6C, save_get_player_typed_name(i));
                sprintf(D_80054B6C + strlen(save_get_player_typed_name(i)), D_8005B830);
            } else {
                sprintf(D_80054B6C, race_get_player_driver_name(i));
                sprintf(D_80054B6C + strlen(race_get_player_driver_name(i)), D_8005B830);
            }
            switch (t) {
            case 0:
                sprintf(D_80054B6C + strlen(D_80054B6C), text_get_string(0x51));
                break;
            case 1:
                sprintf(D_80054B6C + strlen(D_80054B6C), text_get_string(0x52));
                break;
            case 2:
                sprintf(D_80054B6C + strlen(D_80054B6C), text_get_string(0x53));
                break;
            default:
                sprintf(D_80054B6C + strlen(D_80054B6C), text_get_string(0x54), t + 1);
                break;
            }
            text_to_uppercase(D_80054B6C);
            text_draw_string(0, D_80054B6C, D_80049A00->w * 30 / 640,
                D_80049A00->h * 242 / 480 + (text_get_line_height(0) + D_80049A00->h * 10 / 480) * (i + 1), D_800D7198, 0x11);
        }
    }
}
