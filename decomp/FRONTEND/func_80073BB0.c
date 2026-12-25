/* menu_draw_arcade_track_info - Draws the facts of the highlighted arcade track: picture and map, length, the two main road surfaces in percent, the record with its holder, and each player's own best lap. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 p; s16 w, h; } G;
typedef struct { u8 p[0x1C]; Rect r; } Tex;
typedef struct { s32 f0; s16 id; u8 b6; s8 car; } M;
typedef struct { u8 n, sub; } Lv;
typedef struct { s32 id; u8 n; } It;
typedef struct { u8 name[4]; u32 a : 7, t : 16, c : 9; } Rec;
typedef struct { u8 p[0x1210]; Rec r[8][3]; } Best;
typedef struct { u32 a : 7, on : 1, c : 24; u32 t; } Lap;
typedef struct { u8 p[0x4BC]; Lap r[8][3]; } Plr;
typedef struct { s32 v[8]; } Tb;
extern G *D_80049A00;
extern u8 D_80054B6C[];
extern Col D_80091974;
extern Col D_80091978;
extern Rect D_8009AA90;
extern Tex *D_8009AB6C[];
extern u8 D_8005B134[];
extern u8 D_8005B1C4[];
extern u8 D_8005B298[];
extern u8 D_8005B2A0[];
extern u8 D_8005B2AC[];
extern u8 D_8005B2B8[];
extern u8 D_8005B2BC[];
extern u8 D_8005B2C4[];
extern u8 D_8005B2CC[];
extern const Tb D_8005B310;
u8 race_get_player_count(void);
Best *save_get_records_table(void);
u8 *race_get_player_driver_name(u8);
u8 save_is_player_guest(u8);
Plr *save_get_player_records(s32);
void track_get_rally(void);
u8 *text_get_string(s32);
void gfx_draw_picture_part(Tex *, Rect *, Rect *, Col *, s32, s32);
s8 *strcat(u8 *, u8 *);
s32 text_measure_width(s32, u8 *);
void text_draw_string(s32, u8 *, s16, s16, Col *, s32);
void sprintf();
void menu_draw_help_line(u8 *, s32);
void menu_draw_stage_map(s32, s32);
u8 menu_get_arcade_surfaces(It **, s32);
s32 menu_get_arcade_track_info_text(s32);
Lv *menu_get_arcade_track_details(s32);

#define W(n) (D_80049A00->w * n / 640)
#define H(n) (D_80049A00->h * n / 480)
#define PUT(x, y) text_draw_string(1, D_80054B6C, x, y, &D_80091978, 0x21)
#define ROW(v) ((s8)((s8)(v) / 3))
#define COL(v) ((s8)((s8)(v) % 3))
#define TIME(t) sprintf(D_80054B6C, D_8005B134, (t) / 6000, (t) / 100 - (t) / 6000 * 60, (t) % 100)

void menu_draw_arcade_track_info(M *arg0) {
    Tb tb = D_8005B310;
    Lv lv;
    It *list;
    s32 x, y;
    s32 i, j, n, m, k, w, cnt;
    u32 t;

    track_get_rally();
    D_8009AA90.x = W(415);
    D_8009AA90.y = H(75);
    D_8009AA90.w = D_8009AB6C[tb.v[arg0->car]]->r.w;
    D_8009AA90.h = D_8009AB6C[tb.v[arg0->car]]->r.h;
    gfx_draw_picture_part(D_8009AB6C[tb.v[arg0->car]], &D_8009AB6C[tb.v[arg0->car]]->r, &D_8009AA90, &D_80091974, 0, 0);
    menu_draw_stage_map(arg0->car, 1);
    y = H(75) + H(80);
    x = W(415);
    sprintf(D_80054B6C, D_8005B298, text_get_string(0x174), menu_get_arcade_track_info_text(arg0->car));
    PUT(x, y);
    y += H(16);
    lv.n = menu_get_arcade_track_details(arg0->car)->n;
    lv.sub = menu_get_arcade_track_details(arg0->car)->sub;
    if (lv.sub == 0)
        sprintf(D_80054B6C, D_8005B2A0, text_get_string(0x175), lv.n);
    else
        sprintf(D_80054B6C, D_8005B2AC, text_get_string(0x175), lv.n, lv.sub);
    strcat(D_80054B6C, D_8005B2B8);
    PUT(x, y);
    y += H(16);
    sprintf(D_80054B6C, D_8005B2BC, text_get_string(0x176));
    PUT(x, y);
    y += H(16);
    m = 0;
    n = 2;
    k = menu_get_arcade_surfaces(&list, arg0->car);
    if (k < n)
        n = k;
    for (j = 0; j < n; j++) {
        sprintf(D_80054B6C, D_8005B2C4, list[j].n, text_get_string(list[j].id + 0x177));
        PUT(x, y);
        y += H(16);
        k = text_measure_width(1, D_80054B6C);
        if (m < k)
            m = k;
    }
    t = save_get_records_table()->r[ROW(arg0->car)][COL(arg0->car)].t;
    TIME(t);
    PUT(W(415) + W(58), H(75) + H(8) * 36);
    cnt = 0;
    sprintf(D_80054B6C, D_8005B1C4, &save_get_records_table()->r[ROW(arg0->car)][COL(arg0->car)]);
    PUT(W(415), H(75) + H(8) * 36);
    text_draw_string(1, text_get_string(0x17C), W(415), H(75) + H(8) * 36 - H(16), &D_80091978, 0x21);
    for (i = 0; i < race_get_player_count(); i++) {
        if (save_is_player_guest(i) == 0) {
            cnt++;
            if (save_get_player_records(i)->r[ROW(arg0->car)][COL(arg0->car)].on) {
                t = save_get_player_records(i)->r[ROW(arg0->car)][COL(arg0->car)].t;
                TIME(t);
            } else
            {
                sprintf(D_80054B6C, D_8005B2CC);}
            PUT(W(415) + W(58), H(75) + H(8) * 36 - (cnt + 2) * H(16));
            sprintf(D_80054B6C, D_8005B1C4, race_get_player_driver_name(i));
            PUT(W(415), H(75) + H(8) * 36 - (cnt + 2) * H(16));
        }
    }
    if (cnt > 0)
        text_draw_string(1, text_get_string(0x17D), W(415), H(75) + H(8) * 36 - (cnt + 3) * H(16), &D_80091978, 0x21);
    menu_draw_help_line(text_get_string(0xE2), 1);
}
