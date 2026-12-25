/* menu_draw_stage_details - Writes the details of the chosen stage in the service area: leg and stage number, name, start hour, length and how much of each road surface it has. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 p; s16 w, h; u8 q[0x30]; s32 f38; } G;
typedef struct { s32 id; u8 n; } Ent;
typedef struct { u8 a, b; } Pair;
extern G *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B5E0[], D_8005B5E8[], D_8005B5EC[], D_8005B5F4[], D_8005B5FC[], D_8005B608[], D_8005B614[], D_8005B620[], D_8005B624[], D_8005B62C[], D_8005B634[];
extern Col D_80077CF8;
extern Col D_80077D00;
extern Col D_80077D04;
s32 text_measure_width(s32, u8 *);
s32 race_get_game_mode(void);
s32 race_get_difficulty(void);
s32 trk_get_stage_hour(s32, s32, u8);
s32 track_get_rally(void);
s32 race_get_rally_stage_count(s32, u8);
void sprintf();
u8 *text_get_string(s32);
void gfx_draw_color_box(s32 *, Rect *, Col *, s32);
void strcat(u8 *, u8 *);
s32 trk_get_surface_mix(Ent **, s32, s32);
s32 trk_get_stage_info_name(s32, s32);
Pair *trk_get_stage_info(s32, s32);
void menu_grow_box_one_way(s32, Rect *, u8, s32);
void text_draw_typed(s32, s32, s32, u8 *, s16, s16, Col *, Col *, s32);
#define W(n) (D_80049A00->w * (n) / 640)
#define H(n) (D_80049A00->h * (n) / 480)
#define Y(n) ((n) * D_80049A00->h / 480)

void menu_draw_stage_details(s32 arg0, s32 arg1) {
    Pair p;
    Rect rc;
    Ent *list;
    s32 x0, x, y, i, n, m, max, y1;

    x0 = W(450);
    x = x0;
    y = 190;
    rc.w = 2;
    rc.h = D_80049A00->h / 20;
    rc.y = H(172);
    menu_grow_box_one_way(0, &rc, 0, 1);
    if ((u8)race_get_game_mode() == 0 || (u8)race_get_game_mode() == 1) {
        s32 k;
        if (arg1 == 10) {
            switch ((u8)race_get_difficulty()) {
            default:
                k = 3;
                break;
            case 0:
                k = 2;
                break;
            case 2:
                k = 4;
                break;
            }
        } else {
            k = arg1 / 4 + 1;
        }
        sprintf(D_80054B6C, D_8005B5E0, text_get_string(0xF6), k);
        text_draw_typed(3, 4, 0, D_80054B6C, x, Y(y), &D_80077CF8, &D_80077D00, 0x11);
        x += text_measure_width(0, D_80054B6C);
        x += text_measure_width(0, D_8005B5E8);
        rc.x = x;
        gfx_draw_color_box(&D_80049A00->f38, &rc, &D_80077D04, 1);
        x += 2 + text_measure_width(0, D_8005B5E8);
        if (arg1 == 10) {
            sprintf(D_80054B6C, text_get_string(0x138), (u8)race_get_rally_stage_count((u8)track_get_rally(), race_get_difficulty()), (u8)race_get_rally_stage_count((u8)track_get_rally(), race_get_difficulty()));
        } else {
            sprintf(D_80054B6C, text_get_string(0x138), arg1 + 1, (u8)race_get_rally_stage_count((u8)track_get_rally(), race_get_difficulty()));
        }
        text_draw_typed(3, 4, 0, D_80054B6C, x, Y(y), &D_80077CF8, &D_80077D00, 0x11);
    } else {
        if (arg1 == 10) {
            sprintf(D_80054B6C, D_8005B5EC, text_get_string(0x97), text_get_string(0x139));
        } else {
            sprintf(D_80054B6C, D_8005B5E0, text_get_string(0x97), arg1 + 1);
        }
        text_draw_typed(3, 4, 0, D_80054B6C, x, Y(y), &D_80077CF8, &D_80077D00, 0x11);
    }
    sprintf(D_80054B6C, D_8005B5F4, text_get_string(0xFB), trk_get_stage_info_name(arg0, arg1));
    y += 20;
    text_draw_typed(3, 5, 1, D_80054B6C, x0, Y(y), &D_80077CF8, &D_80077D00, 0x11);
    sprintf(D_80054B6C, D_8005B5FC, text_get_string(0xF7), (u16)((u16)trk_get_stage_hour(arg0, arg1, 0) / 100));
    y += 14;
    text_draw_typed(3, 5, 1, D_80054B6C, x0, Y(y), &D_80077CF8, &D_80077D00, 0x11);
    y += 14;
    p.a = trk_get_stage_info(arg0, arg1)->a;
    p.b = trk_get_stage_info(arg0, arg1)->b;
    if (p.b == 0) {
        sprintf(D_80054B6C, D_8005B608, text_get_string(0xF8), p.a);
    } else {
        sprintf(D_80054B6C, D_8005B614, text_get_string(0xF8), p.a, p.b);
    }
    strcat(D_80054B6C, D_8005B620);
    text_draw_typed(3, 5, 1, D_80054B6C, x0, Y(y), &D_80077CF8, &D_80077D00, 0x11);
    sprintf(D_80054B6C, D_8005B624, text_get_string(0xF9));
    y += 14;
    text_draw_typed(3, 5, 1, D_80054B6C, x0, Y(y), &D_80077CF8, &D_80077D00, 0x11);
    y += 14;
    x = x0;
    n = (u8)trk_get_surface_mix(&list, arg0, arg1);
    m = 2;
    max = 0;
    y1 = y;
    if (n < m) m = n;
    for (i = 0; i < m; i++) {
        s32 t;
        sprintf(D_80054B6C, D_8005B62C, list[i].n, text_get_string(list[i].id + 0xD0));
        text_draw_typed(3, 5, 1, D_80054B6C, x0, Y(y), &D_80077CF8, &D_80077D00, 0x11);
        y += 14;
        t = text_measure_width(5, D_80054B6C);
        if (t > max) max = t;
    }
    max += text_measure_width(5, D_8005B634);
    y = y1;
    x += max;
    for (i = m; i < n; i++) {
        sprintf(D_80054B6C, D_8005B62C, list[i].n, text_get_string(list[i].id + 0xD0));
        text_draw_typed(3, 5, 1, D_80054B6C, x, Y(y), &D_80077CF8, &D_80077D00, 0x11);
        y += 14;
    }
    sprintf(D_80054B6C, text_get_string(0x13A));
    y = H(381);
    text_draw_typed(3, 5, 1, D_80054B6C, x0, y, &D_80077CF8, &D_80077D00, 0x21);
}
