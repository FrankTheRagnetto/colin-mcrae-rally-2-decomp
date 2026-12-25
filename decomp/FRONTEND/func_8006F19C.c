/* menu_draw_arcade_car_choice - Draws the car choice screen of the arcade modes; it shows the same things as the rally one: player's turn, car pictures, driven wheels, two bars and the strip of names. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { u8 *text; s16 id; s8 n, cur; s32 icon; } Item;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 p; s16 w, h; u8 pad[0x30]; u8 env[4]; } Scr;
typedef struct { u8 c[4]; } Col;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern Col D_8005B130;
extern u8 D_8005B1C4[];
extern Col D_8005B274;
extern u8 D_80091974[];
extern u8 D_80091978[];
extern u8 D_8009ABF0[];
extern s32 D_8009B530[];
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
s32 car_get_base_model(s32);
u8 race_get_player_count(void);
u8 *race_get_player_driver_name(u8);
void sprintf();
u8 *text_get_string(s32);
u8 *strcpy(u8 *, u8 *);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
void gfx_draw_picture_at(s32, s32, s32, Col *, s32);
void menu_draw_option_strip(void *, s32);
void menu_draw_elapsed_time(void);
void menu_draw_help_line(u8 *, s32);
void menu_get_car_ratings(s32, s32 *, s32 *, s32 *);
void *menu_get_car_strip(void);
u8 menu_get_players_left(void);
Item *menu_get_main_page(void);
s32 menu_get_car_picture_left(s32);
s32 menu_get_car_picture_middle(s32);
s32 menu_get_car_picture_right(s32);
s32 menu_draw_heading_trail(s32, s32, s32, s32, s32, u8 **, s32);
void menu_draw_path_step(s32, s32, u8 *, s32, u8 *);

static inline void title(Item *a, s32 x, s32 y, u8 *t) {
    if (a->text != 0) {
        strcpy(D_80054B6C, a->text);
    } else {
        strcpy(D_80054B6C, text_get_string(a->id));
    }
    menu_draw_path_step(x, y, t, 1, D_80054B6C);
}
static inline void icon(Item *a, s32 x, s32 y, u8 **s, s32 n, s32 m) {
    if (a->icon != 0 && a != menu_get_main_page()) {
        x = menu_draw_heading_trail(a->icon, x, y, 0, n, s, m);
    }
    title(a, x, y, D_80091974);
}

static inline void bar(s32 x, s32 y, s32 n, u8 *s) {
    Rect r;
    s32 i;

    r.x = x;
    r.y = y;
    r.w = 8;
    r.h = 8;
    for (i = 0; i < 11; i++) {
        if (i < n) gfx_draw_color_box(D_80049A00->env, &r, D_80091974, 0);
        else gfx_draw_color_box(D_80049A00->env, &r, D_80091978, 0);
        r.x += r.w + 2;
    }
    if (s != 0) text_draw_string(1, s, r.x, y + 0x18, D_80091978, 0x14);
}

void menu_draw_arcade_car_choice(Item *arg0) {
    u8 *s[2];
    u8 buf[8];

    menu_draw_elapsed_time();
    sprintf(D_8009ABF0, text_get_string(0xC5), (u8)race_get_player_count() - menu_get_players_left());
    { u8 k = race_get_player_count(); u8 v = menu_get_players_left(); k--; strcpy(buf, race_get_player_driver_name(k - v)); }
    s[0] = D_8009ABF0;
    s[1] = buf;
    icon(arg0, D_80049A00->w * 24 / 640, D_80049A00->h * 46 / 480 + 6, s, 2, 2);
    menu_draw_option_strip(menu_get_car_strip(), 1);
    if (menu_get_car_picture_left(arg0->cur) != 0) {
        Col a = D_8005B274;
        Col b = D_8005B130;
        s32 p, q, t;
        gfx_draw_picture_at(menu_get_car_picture_left(D_8009B530[arg0->cur]), 0x38, 0x89, &a, 0);
        gfx_draw_picture_at(menu_get_car_picture_middle(D_8009B530[arg0->cur]), 0x100, 0x89, &a, 0);
        gfx_draw_picture_at(menu_get_car_picture_right(D_8009B530[arg0->cur]), 0x1F4, 0x8C, &b, 0);
        menu_get_car_ratings(car_get_base_model(D_8009B530[arg0->cur]), &p, &q, &t);
        sprintf(D_80054B6C, D_8005B1C4, text_get_string(t + 0x16C));
        text_draw_string(1, D_80054B6C, 0x262, 0xF5, D_80091978, 0x14);
        bar(500, 0x10C, p, text_get_string(0x16F));
        bar(500, 0x12C, q, text_get_string(0x170));
    }
    menu_draw_help_line(text_get_string(0xE2), 1);
}
