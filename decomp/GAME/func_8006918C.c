/* menu_show_loading_screen - Puts up the loading screen with an empty bar at the start of a stage; skipped when the same stage is already loaded for the next driver. */
typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x0, x4, w, h, rest[34]; } Env;
typedef struct { u8 p[4]; s16 w, h; } Scr;
typedef struct { u32 a : 3; u32 b : 3; u32 pad : 26; } Cfg;
extern Scr *D_80049A00;
void sys_fill_memory(void *, s32, s32);
u8 race_get_game_mode(void);
u8 race_is_taking_turns(void);
Cfg *race_get_knockout_bracket(void);
u8 race_get_current_turn(void);
void gfx_set_background_dimmed(s32, s32, s32, s32);
void menu_draw_loading_bar(s32, s32);

static inline u8 skip(void) {
    Cfg *c = race_get_knockout_bracket();

    if (race_get_game_mode() == 4 && c->b > 5 - c->a) {
        return 1;
    }
    if (race_is_taking_turns() && race_get_current_turn()) {
        return 1;
    }
    return 0;
}

void menu_show_loading_screen(s32 arg0, u8 arg1) {
    Env a, b;
    s32 i;

    sys_fill_memory(&b, 0, sizeof(b));
    b.w = D_80049A00->w;
    b.h = D_80049A00->h;
    a = b;
    if (!skip() && !arg1) {
        gfx_set_background_dimmed(1, 0x78, 0x90, 0xB5);
        for (i = 0; i < 3; i++) {
            menu_draw_loading_screen();
            if (i >= 2) {
                gfx_set_background_dimmed(0, 0, 0, 0);
            }
            gfx_present_frame();
            menu_draw_loading_bar(0, 0);
        }
    }
}
