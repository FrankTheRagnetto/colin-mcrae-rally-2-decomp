/* race_run_state_machine - The race's main entry, called over and over: the first time it works out how the players share the race and sets up its phases, then it runs the current phase or the pause menu. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { u32 p0 : 5; u32 p1 : 5; u32 r : 22; } Pair;
typedef struct { Pair p; s32 x4, x8; } Ent;
typedef struct {
    u32 a : 3; u32 type : 3; u32 b6 : 6; u32 idx : 4; u32 b16 : 16;
    Pair p; s32 x8, xC;
    Ent c[2]; Ent b[4]; Ent s[1];
} Mode;
typedef struct { s32 x0, x4; } Pad;
extern u8 D_800D6BF0;
extern u8 D_800D6BF1;
extern u8 D_800D6BF4;
extern u8 D_800D6BF5;
extern u8 D_800D6BF8[];
extern u8 D_800D6C50[];
extern Pad D_800DA328[];
extern u8 D_800DA338[];
extern s32 D_800DA348;
void gfx_set_race_view_distances(s32);
u8 race_get_player_count(void);
u8 race_get_game_mode(void);
u8 race_is_taking_turns(void);
s8 ai_get_computer_driver(u8);
Mode *race_get_knockout_bracket(void);
void race_set_view_count(u8);
u8 race_is_championship_finale(void);
void sys_advance_stages(u8 *);
void sys_init_stage_entry(Pad *, s32, u8);
void sys_init_stage_machine(u8 *, s32, Pad *, u8 *, u8 *);
void sys_run_stage_updates(u8 *);
void sys_run_stage_drawing(u8 *);
void menu_run_pause(void);
u8 race_is_paused(void);
void race_draw_paused_views(u8 *);
void race_reset_turn(void);
void car_init_lists_and_pads(s32);
void hud_reset_speedo(void);

static inline u8 both(Mode *m) {
    u8 r = 1;

    switch (m->type) {
    case 1:
        if (ai_get_computer_driver(m->s[m->idx].p.p0) != -1 || ai_get_computer_driver(m->s[m->idx].p.p1) != -1) r = 0;
        break;
    case 2:
        if (ai_get_computer_driver(m->b[m->idx].p.p0) != -1 || ai_get_computer_driver(m->b[m->idx].p.p1) != -1) r = 0;
        break;
    case 3:
        if (ai_get_computer_driver(m->c[m->idx].p.p0) != -1 || ai_get_computer_driver(m->c[m->idx].p.p1) != -1) r = 0;
        break;
    case 4:
        if (ai_get_computer_driver(m->p.p0) != -1 || ai_get_computer_driver(m->p.p1) != -1) r = 0;
        break;
    }
    return r;
}

s32 race_run_state_machine(void) {
    Mode *m;
    u8 cars;
    s32 kind;
    u8 num;
    u8 i;

    if (D_800D6BF0 != 0 && D_800D6BF1 == 0 && D_800D6BF4 == 0) {
        if (race_is_paused()) {
            menu_run_pause();
            race_draw_paused_views(D_800DA338);
        } else {
            sys_run_stage_updates(D_800DA338);
            sys_run_stage_drawing(D_800DA338);
        }
        sys_advance_stages(D_800DA338);
    } else {
        m = race_get_knockout_bracket();
        if (D_800D6BF0 == 0) race_reset_turn();
        cars = race_get_player_count();
        if (race_get_game_mode() == 4) {
            if (both(m)) {
                kind = 3;
                num = 2;
            } else {
                kind = 2;
                num = 1;
            }
        } else if (!race_is_championship_finale()) {
            if ((u8)cars < 2) {
                kind = 0;
                num = 1;
            } else if (race_get_game_mode() == 3 || (u8)cars > 2 || race_is_taking_turns()) {
                kind = 4;
                num = 1;
            } else {
                kind = 1;
                num = 2;
            }
        } else {
            kind = 0;
            num = 1;
        }
        race_set_view_count(num);
        D_800DA348 = kind;
        for (i = 0; i < num; i++) {
            if (D_800D6BF4 != 0) {
                D_800D6BF5 = 1;
                sys_init_stage_entry(&D_800DA328[i], 3, kind);
            } else {
                sys_init_stage_entry(&D_800DA328[i], 0, kind);
            }
        }
        sys_init_stage_machine(D_800DA338, num, D_800DA328, D_800D6BF8, D_800D6C50);
        if (D_800D6BF4 != 0) {
            gfx_set_race_view_distances(-1);
            car_init_lists_and_pads(2);
            hud_reset_speedo();
        }
        D_800D6BF0 = 1;
        D_800D6BF1 = 0;
        D_800D6BF4 = 0;
    }
    return 0;
}
