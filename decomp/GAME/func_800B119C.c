/* menu_draw_championship_standings - Draws the scrolling championship table: position, driver, car and total points. Drivers level on points also show a second number, their count of rally wins, which breaks the tie. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 p; s16 w, h; u8 q[0x30]; s32 f38; } G;
typedef struct { u8 p[0x1B]; u8 f1B; } Menu;
extern G *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B864[];
extern u8 D_8005B874[];
extern u8 D_8005B880[];
extern Col D_800D7198;
extern Col D_800D71A0;
extern Col D_800D71A4;
extern Rect D_800DED5C;
extern s32 D_800E11D0;
extern u8 D_800E11D8;
extern u8 D_800E11D9;
extern u8 D_800E11E4[];
u8 *car_get_model_name(s32);
void text_set_unused_value(s32);
s32 race_get_player_count(void);
u8 *race_get_player_driver_name(s32);
s32 race_get_player_car(s32);
void text_draw_string(s32, u8 *, s16, s16, Col *, s32);
s32 track_get_rally(void);
u8 *race_get_rival_driver_name(s32);
s32 car_get_rival_car(s32);
s32 race_get_championship_driver_at_place(s32);
s32 race_get_championship_points(s32);
s32 race_get_championship_wins(s32);
void text_to_uppercase(u8 *);
void sprintf();
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
void gfx_draw_color_box(s32 *, Rect *, Col *, s32);
void menu_draw_position_box_outline(s32, s32);
void menu_draw_page_heading(s32, s32, u8 *, u8 *, u8 *, s32);
s32 race_get_player_competitor_number(s32);
#define W(n) (D_80049A00->w * (n) / 640)
#define H(n) (D_80049A00->h * (n) / 480)

void menu_draw_championship_standings(Menu *arg0) {
    s32 x = W(30);
    s32 i, j, k, r, pts;
    s32 n;
    u8 found, same;
    u8 *flag;

    n = 6;
    if (D_800E11D9 | D_800E11D8) n = 5;
    flag = D_8005B880;
    D_800DED5C.x = 0;
    D_800DED5C.y = 0;
    D_800DED5C.w = D_80049A00->w;
    D_800DED5C.h = D_80049A00->h;
    text_set_unused_value(0);
    gfx_draw_color_box(&D_80049A00->f38, &D_800DED5C, &D_800D71A4, 0);
    gfx_draw_color_box(&D_80049A00->f38, &D_800DED5C, &D_800D71A4, 0);
    menu_draw_page_heading(x, H(67), text_get_string((u8)track_get_rally()), text_get_string(0x42), text_get_string(0x8D), 0);
    for (i = 0; i < 16; i++) {
        D_800E11E4[i] = race_get_championship_points(race_get_championship_driver_at_place(i));
    }
    for (i = 0; i < n; i++) {
        if (D_800E11D8) {
            i++;
            k = i + arg0->f1B - 1;
        } else if (D_800E11D9) {
            i++;
            k = i + arg0->f1B;
        } else {
            k = i + arg0->f1B;
        }
        r = race_get_championship_driver_at_place(k);
        pts = race_get_championship_points(r);
        found = 0;
        same = 0;
        for (j = 0; j < (u8)race_get_player_count(); j++) {
            if (race_get_player_competitor_number(j) == r) {
                found = 1;
                break;
            }
        }
        if (found) {
            strcpy(D_80054B6C, race_get_player_driver_name((u8)j));
        } else {
            strcpy(D_80054B6C, race_get_rival_driver_name(r));
        }
        text_draw_string(1, D_80054B6C, W(92), H(128) - D_80049A00->h / 60 + H(52) * i - D_800E11D0, &D_800D7198, 9);
        if (found) {
            strcpy(D_80054B6C, car_get_model_name((u8)race_get_player_car((u8)j)));
            text_to_uppercase(D_80054B6C);
            D_800DED5C.y = H(128) + H(52) * i - D_800E11D0 - 1;
            D_800DED5C.h = H(165) - H(128) + 1;
            D_800DED5C.x = D_80049A00->w / 20;
            D_800DED5C.w = W(66) - D_80049A00->w / 20;
            gfx_draw_color_box(&D_80049A00->f38, &D_800DED5C, &D_800D71A0, 0);
        } else {
            strcpy(D_80054B6C, car_get_model_name((u8)car_get_rival_car(r)));
            text_to_uppercase(D_80054B6C);
            menu_draw_position_box_outline(i, 0);
        }
        text_draw_string(0, D_80054B6C, W(92), H(165) + H(52) * i - D_800E11D0, &D_800D7198, 0x21);
        sprintf(D_80054B6C, D_8005B864, pts);
        text_draw_string(1, D_80054B6C, W(542), H(128) - D_80049A00->h / 60 + H(52) * i - D_800E11D0, &D_800D7198, 9);
        if (flag[0] && D_800E11E4[k]) {
            s32 m;
            for (m = 0; m < 16; m++) {
                if (m != k && D_800E11E4[k] == D_800E11E4[m]) {
                    if (race_get_championship_wins(r) == 1) {
                        sprintf(D_80054B6C, text_get_string(0xB9), race_get_championship_wins(r));
                    } else {
                        sprintf(D_80054B6C, text_get_string(0xB7), race_get_championship_wins(r));
                    }
                    text_draw_string(1, D_80054B6C, W(510), H(128) - D_80049A00->h / 60 + H(52) * i - D_800E11D0, &D_800D7198, 0xC);
                    if (k > 0 && race_get_championship_wins(race_get_championship_driver_at_place(k - 1)) == race_get_championship_wins(r) && D_800E11E4[k - 1] == D_800E11E4[k]) {
                        same = 1;
                    }
                    break;
                }
            }
        }
        if (same) {
            sprintf(D_80054B6C, D_8005B874);
        } else {
            sprintf(D_80054B6C, D_8005B864, k + 1);
        }
        text_draw_string(1, D_80054B6C, W(32) + (W(66) - W(32)) / 2, H(128) + H(52) * i + (H(165) - H(128)) / 2 + H(8) - D_800E11D0, &D_800D7198, 0x12);
        if (D_800E11D8 || D_800E11D9) {
            i--;
        }
    }
    text_set_unused_value(0);
}
