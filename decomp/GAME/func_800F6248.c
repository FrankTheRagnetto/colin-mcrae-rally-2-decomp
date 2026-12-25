/* menu_draw_arcade_final_places - Draws the closing page of an arcade championship: the group and difficulty, then each player's name with the final place, with an extra heading if a player made the top three. */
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
extern u8 D_8005B8C8[];
extern u8 D_800D7198[];
extern u8 D_800D71A4[];
extern RC D_800DED5C;
s32 text_measure_width(s32, u8 *);
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
void gfx_draw_color_box(s32 *, RC *, u8 *, s32);
s32 text_get_line_height(s32);
void text_set_unused_value(s32);
u8 race_get_difficulty(void);
u8 *race_get_player_driver_name(u8);
u8 race_get_arcade_level(void);
u8 race_get_view_count(void);
s32 race_get_arcade_place(s32);
void text_to_uppercase(u8 *);
void sprintf(u8 *, u8 *, ...);
u8 *text_get_string(s32);
s32 strlen(u8 *);
void strcpy(u8 *, u8 *);
#define W(n) (D_80049A00->w * n / 640)
#define H(n) (D_80049A00->h * n / 480)

void menu_draw_arcade_final_places(void) {
    s32 i, t;
    u8 done = 0;
    s32 x = W(30);

    D_800DED5C.x = 0;
    D_800DED5C.y = 0;
    D_800DED5C.w = D_80049A00->w;
    D_800DED5C.h = D_80049A00->h;
    text_set_unused_value(0);
    gfx_draw_color_box(&D_80049A00->f38, &D_800DED5C, D_800D71A4, 0);
    gfx_draw_color_box(&D_80049A00->f38, &D_800DED5C, D_800D71A4, 0);
    sprintf(D_80054B6C, text_get_string(0x43), 98 - race_get_arcade_level());
    text_draw_string(2, D_80054B6C, x, H(242), D_800D7198, 0x11);
    x += text_measure_width(2, D_80054B6C);
    for (i = 0; i < race_get_view_count(); i++) {
        t = race_get_arcade_place(i);
        if (!done && t < 3) {
            x += W(8);
            D_800DED5C.x = x;
            D_800DED5C.y = H(242) - text_get_line_height(2) + H(4);
            D_800DED5C.w = 2;
            D_800DED5C.h = H(41);
            gfx_draw_color_box(&D_80049A00->f38, &D_800DED5C, D_800D7198, 0);
            x += W(8);
            strcpy(D_80054B6C, text_get_string(race_get_difficulty() + 0x8E));
            text_draw_string(2, D_80054B6C, x, H(242), D_800D7198, 0x11);
            x += text_measure_width(2, D_80054B6C);
            x += W(8);
            D_800DED5C.x = x;
            gfx_draw_color_box(&D_80049A00->f38, &D_800DED5C, D_800D7198, 0);
            x += W(8);
            text_draw_string(2, text_get_string(0x49), x, H(242), D_800D7198, 0x11);
            done = 1;
        }
        sprintf(D_80054B6C, D_8005B8C8, race_get_player_driver_name(i));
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
        text_draw_string(0, D_80054B6C, W(30), H(242) + (text_get_line_height(0) + H(10)) * (i + 1), D_800D7198, 0x11);
    }
    text_set_unused_value(0);
}
