/* hud_draw_message - Writes a race message in the middle of a player's view, with an optional shadow; only the first message of each picture is shown. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 unk0; s16 w, h; } Scr;
typedef struct { s16 x, y, w, h; } Rect;
extern Scr *D_80049A00;
extern u8 D_800D6ED4[];
extern u8 D_800DB3B8;
s32 text_measure_width(s32, u8 *);
void text_draw_string(s32, u8 *, s16, s16, void *, s32);
s32 text_get_text_height(u8, u8 *);
u8 gfx_is_split_stacked(void);
u8 *save_get_player_race_display(u8);
u8 race_get_current_turn(void);
u8 gfx_is_split_screen(void);
Rect *gfx_get_view_area(s32);

void hud_draw_message(u8 *arg0, void *arg1, s32 arg2, u8 arg3, s32 arg4, s32 arg5) {
    Rect *r;
    s32 off, x, y, align, top, t;
    u8 split; u8 q; s32 q2, h, l2;

    if (D_800DB3B8 == 0) {
        D_800DB3B8 = 1;
        off = 0;
        
        r = gfx_get_view_area(arg2);
        if (gfx_is_split_screen()) {
            split = 1;
            if (gfx_is_split_stacked()) {
                if (arg2 == 1) {
                    off = D_80049A00->h / 2;
                }
                off -= (D_80049A00->h * 0x2333) >> 16;
            } else {
                x = D_80049A00->w / 4; off = (D_80049A00->h * 0x2333) >> 16;
            }
        } else { split = 0; }


        top = off + ((D_80049A00->h * 0x4000) >> 16);
        if (!split) { u8 *w; do { w = save_get_player_race_display(race_get_current_turn() + arg2); } while (0); if ((*w & 3) == 1) { t = off + 0x10; top = t + ((D_80049A00->h * 0x4000) >> 16); } }

        do { text_measure_width(2, arg0); } while (0);
        text_get_text_height(2, arg0);
        y = top;
        x = r->x + r->w / 2;
        if (arg4 != -1) {
            x = arg4;
            y = arg5;
            align = 9;
        } else {
            align = 0x12;
        }
        if (arg3) {
            text_draw_string(2, arg0, x + 1, y + D_80049A00->h / 96 + 1, D_800D6ED4, align);
        }
        text_draw_string(2, arg0, x, y + D_80049A00->h / 96, arg1, align);
    }
}
