/* menu_draw_stage_select - Draws the page for choosing a stage: picture and map, length, the two main road surfaces in percent, the record with its holder, and each player's own best time. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 *text; s32 id : 16; u32 f0 : 1; u32 on : 1; s16 kind; u8 n; u8 sel; s32 pad[2]; } Item;
typedef struct Menu { u8 *name; s16 id; s8 n, sel; struct Menu *parent; s32 pC; Item it[1]; } Menu;
typedef struct { u8 pad[4]; s16 w, h; u8 pad8[0x30]; u8 vp[4]; } Screen;
typedef struct { u8 pad[0x1C]; u8 r[4]; s16 w, h; } Img;
extern Screen *D_80049A00;
extern u8 D_80054B6C[], D_8005B134[], D_8005B1C4[], D_8005B298[], D_8005B2A0[], D_8005B2AC[], D_8005B2B8[], D_8005B2BC[], D_8005B2C4[], D_8005B2CC[];
extern u8 D_80091974[], D_80091978[], D_8009197C[], D_80091980[], D_80091984[];
extern Rect D_8009AA90;
extern Img *D_8009AB6C[];
void text_draw_string(u8, u8 *, s16, s16, u8 *, s32);
void sprintf();
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
void gfx_draw_picture_part();
s32 text_measure_width(u8, u8 *);
void menu_draw_option_strip(void *, s32);
void menu_draw_help_line(u8 *, s32);
void menu_draw_path_step(s32, s32, u8 *, s32, u8 *);
void menu_draw_elapsed_time(void);
s32 menu_draw_heading_trail(Menu *, s32, s32, s32, s32, u8 **, s32);
Menu *menu_get_main_page(void);
#define W(n) (D_80049A00->w * (n) / 640)
#define H(n) (D_80049A00->h * (n) / 480)
typedef struct { u8 name[4]; u32 who : 6; u32 gear : 1; u32 time : 16; } Rec;
typedef struct { u8 pad[0x654]; Rec r[1][11]; } Recs;
typedef struct { u8 a : 7; u8 done : 1; u8 pad[3]; u32 t; } Leg;
typedef struct { Leg e[12]; } Row;
typedef struct { u8 pad[0x150]; Row r[1]; } Run;
typedef struct { s32 id; u8 n; } Need;
u8 race_get_player_count(void);
u8 race_get_game_mode(void);
Recs *save_get_records_table(void);
u8 *race_get_player_driver_name(u8);
u8 save_is_player_guest(u8);
Run *save_get_player_records(s32);
u8 track_get_rally(void);
void strcat(u8 *, u8 *);
void menu_draw_stage_map(s32, s32);
void *menu_get_stage_strip(void);
u8 menu_get_stage_surfaces(Need **, s32, s32);
s32 menu_get_stage_info_text(s32, s32);
u8 *menu_get_stage_details(s32, s32);
#define DRAW(s, x, y) text_draw_string(1, s, x, y, D_80091978, 0x21)
#define LINE H(0x10)
#define BASE (H(0x4B) + H(8) * 36)
#define TIME(t) sprintf(D_80054B6C, D_8005B134, (t) / 6000, (t) / 100 - (t) / 6000 * 60, (t) % 100)

void menu_draw_stage_select(Menu *m) {
    u8 *opt[2];
    u8 d[2];
    Need *list;
    s32 stage, sel, n, n2, x, y, i, k, big, cnt, x2, y2, j;
      u32 t;
    u8 *tc;
    u8 **op;

    stage = track_get_rally();
    sel = m->sel;
    switch (race_get_game_mode()) {
    case 2:
        opt[0] = text_get_string(0xD0);
        opt[1] = text_get_string(0xF);
        break;
    case 3:
        opt[0] = text_get_string(0xD0);
        opt[1] = text_get_string(0x10);
        break;
    }
    n = 2;
    menu_draw_option_strip(menu_get_stage_strip(), 1);
    menu_draw_elapsed_time();
    x = W(0x18);
    y = H(0x2E) + 6;
    op = opt;
    if (m->parent != 0 && m != menu_get_main_page()) x = menu_draw_heading_trail(m->parent, x, y, 0, n, op, n);
    tc = D_80091974;
    if (m->name != 0) strcpy(D_80054B6C, m->name);
    else strcpy(D_80054B6C, text_get_string(m->id));
    menu_draw_path_step(x, y, tc, 1, D_80054B6C);
    D_8009AA90.x = W(0x19F);
    D_8009AA90.y = H(0x4B);
    D_8009AA90.w = D_8009AB6C[track_get_rally()]->w;
    D_8009AA90.h = D_8009AB6C[track_get_rally()]->h;
    gfx_draw_picture_part(D_8009AB6C[track_get_rally()], D_8009AB6C[track_get_rally()]->r, &D_8009AA90, D_80091974, 0, 0);
    menu_draw_stage_map(m->sel, 0);
    y2 = H(0x4B) + H(0x50);
    x2 = W(0x19F);
    sprintf(D_80054B6C, D_8005B298, text_get_string(0x174), menu_get_stage_info_text(stage, sel));
    DRAW(D_80054B6C, x2, y2);
    y2 += LINE;
    d[0] = menu_get_stage_details(stage, sel)[0];
    d[1] = menu_get_stage_details(stage, sel)[1];
    if (d[1] == 0) sprintf(D_80054B6C, D_8005B2A0, text_get_string(0x175), d[0]);
    else sprintf(D_80054B6C, D_8005B2AC, text_get_string(0x175), d[0], d[1]);
    strcat(D_80054B6C, D_8005B2B8);
    DRAW(D_80054B6C, x2, y2);
    y2 += LINE;
    sprintf(D_80054B6C, D_8005B2BC, text_get_string(0x176));
    DRAW(D_80054B6C, x2, y2);
    y2 += LINE;
    big = 0;
    n2 = 2;
     k = menu_get_stage_surfaces(&list, stage, sel);
    if (k < n2) n2 = k; 
    for (i = 0; i < n2; i++) {
        sprintf(D_80054B6C, D_8005B2C4, list[i].n, text_get_string(list[i].id + 0x177));
        DRAW(D_80054B6C, x2, y2);
        y2 += LINE;
        k = text_measure_width(1, D_80054B6C);
        if (big < k) big = k;
    }
    t = save_get_records_table()->r[track_get_rally()][m->sel].time;
    TIME(t);
    DRAW(D_80054B6C, W(0x19F) + W(0x3A), BASE);
    cnt = 0;
    sprintf(D_80054B6C, D_8005B1C4, &save_get_records_table()->r[track_get_rally()][m->sel]);
    DRAW(D_80054B6C, W(0x19F), BASE);
    DRAW(text_get_string(0x17C), W(0x19F), BASE - LINE);
    for (j = 0; j < race_get_player_count(); j++) {
        if (!save_is_player_guest(j)) {
            cnt++;
            if (save_get_player_records(j)->r[track_get_rally()].e[m->sel].done) {
                t = save_get_player_records(j)->r[track_get_rally()].e[m->sel].t;
                TIME(t);
            } else {
                sprintf(D_80054B6C, D_8005B2CC);
            }
            DRAW(D_80054B6C, W(0x19F) + W(0x3A), BASE - (cnt + 2) * LINE);
            sprintf(D_80054B6C, D_8005B1C4, race_get_player_driver_name(j));
            DRAW(D_80054B6C, W(0x19F), BASE - (cnt + 2) * LINE);
        }
    }
    if (cnt > 0) DRAW(text_get_string(0x17D), W(0x19F), BASE - (cnt + 3) * LINE);
    menu_draw_help_line(text_get_string(0xE2), 1);
}
