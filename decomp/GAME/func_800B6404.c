/* hud_draw_best_times_panel - Draws the panel of times to beat in time trial and arcade: the record with its holder's name, the player's own best, the best of this session and the latest lap. A time just beaten flashes brighter. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { u8 p0[4]; s16 w, h; u8 p8[0x30]; u8 ot[4]; } Env;
typedef struct { char name[4]; u32 v; } Best;
typedef struct { char name[4]; u32 v; } Rec;
typedef struct { u8 p0[0x150]; Best a[8][12]; u8 p450[0x6C]; Best b[8][3]; } Drv;
typedef struct { u8 p0[0x654]; Rec a[34][11]; u8 p1204[0xC]; Rec b[8][3]; } Tab;
extern Env *D_80049A00;
extern char D_80054B6C[];
extern char D_8005B8D4[];
extern char D_8005B8FC[];
extern u32 D_800D71DC;
extern Col D_800D7214;
extern Col D_800D7218;
extern Col D_800D7238;
extern u8 D_800E1470[];
extern char D_800E14A0[];
extern s8 D_800E14AC[];
extern u8 D_800E14B0[];
extern u8 D_800E14CC[];
extern u8 D_800E14D0[];
s32 math_div_fixed(s32, s32);
void text_draw_string(u8, char *, s16, s16, Col *, s32);
s32 race_get_game_mode(void);
Tab *save_get_records_table(void);
s32 race_is_catch_up_help_on(void);
char *race_get_player_driver_name(u8);
s32 save_is_player_guest(u8);
Drv *save_get_player_records(s32);
s32 track_get_rally(void);
s32 track_get_stage(void);
s32 race_get_arcade_level(void);
s32 race_get_arcade_race(void);
s32 sprintf(char *, char *, ...);
char *text_get_string(s32);
void gfx_draw_color_box(void *, RECT *, Col *, s32);
s32 race_get_current_turn(void);
void hud_draw_time(u32, s32, s32, s32, s32, Col *, s32, s32, s32);
s32 race_get_last_checkpoint_lap(s32);
u32 race_get_lap_time(s32, s32);

static __inline__ u32 T(u32 v) { v >>= 7; return v & 0xFFFF; }
static __inline__ void TT(u32 *o, u32 v) { *o = v >> 7; *o &= 0xFFFF; }
static __inline__ u32 S7(u32 v) { return v >> 7; }
static __inline__ u32 T3(u32 *p) { return *p >> 7; }
static __inline__ s32 H(void) { return D_80049A00->h; }
static __inline__ s32 pct(s32 v, s32 k) { return (v * k) >> 14; }
static __inline__ s32 pct4(s32 k) { return (D_80049A00->h * k) >> 14; }
static __inline__ s32 pct16(s32 k) { return (D_80049A00->h * k) >> 16; }
static __inline__ void setr(RECT *r, s32 v) { r->y = v; }
static __inline__ s32 sh4(s32 k) { return k >> 4; }
static __inline__ s32 add(s32 a, s32 b) { return a + b; }
static __inline__ s32 Add1(s32 a) { return a + 1; }
static __inline__ void Tm(u32 v, s32 a, s32 b, s32 x, s32 y) { hud_draw_time(v, a, b, (x << 16) | 0x51E4, math_div_fixed(y << 16, D_80049A00->h << 16), &D_800D7214, 0x24, 0, 0); }
void hud_draw_best_times_panel(s32 arg0, RECT *arg1) {
    RECT r;
    char name[8];
    Col c;
    Col base;
    u32 mine, best;
    s32 n, step, h; s16 hh; u8 w7 = 7;
    s32 i, k, row, lev, y;
    u32 val; s32 sz; 
    u8 on; u8 font = 0;

    if ((u8)race_get_game_mode() == 3) {
        mine = save_get_player_records(arg0 + (u8)race_get_current_turn())->a[(u8)track_get_rally()][(u8)track_get_stage()].v;
        best = S7(save_get_records_table()->a[(u8)track_get_rally()][(u8)track_get_stage()].v); best &= 0xFFFF;
        sprintf(name, save_get_records_table()->a[(u8)track_get_rally()][(u8)track_get_stage()].name);
    } else {
        mine = save_get_player_records(arg0 + (u8)race_get_current_turn())->b[(u8)race_get_arcade_level()][(u8)race_get_arcade_race()].v;
        best = S7(save_get_records_table()->b[(u8)race_get_arcade_level()][(u8)race_get_arcade_race()].v); best &= 0xFFFF;
        sprintf(name, save_get_records_table()->b[(u8)race_get_arcade_level()][(u8)race_get_arcade_race()].name);
    }
    h = D_80049A00->h; r.y = arg1->y + ((h * 0x1000) >> 16); step = (h * 0x333) >> 14;
    if ((u8)race_get_game_mode() == 5 || (u8)race_get_game_mode() == 6 || (u8)race_get_game_mode() == 7) {
        n = 4;
        if ((u8)race_is_catch_up_help_on()) n = 2;
    } else {
        n = 3;
    }
    
    for (i = 0; i < n; i++) {
        
        r.x = arg1->x + ((D_80049A00->w * 3) >> 6);
        r.w = (u32)(D_80049A00->w * 0x23D7) >> 15;
        r.h = (D_80049A00->h * 0x333) >> 14;
        lev = D_800E14AC[arg0] - 0x77;
        if (lev < 0) lev = 0;
        row = i; k = i; if ((u8)race_is_catch_up_help_on()) { row = i; k = i + 2; } else { if ((u8)save_is_player_guest(race_get_current_turn() + arg0)) { if (i == 1) continue; if (i >= 2) row = i - 1; } }
        if (k == 0) {
            sprintf(D_80054B6C, D_8005B8FC, text_get_string(0x69), name);
            val = best;
            on = 0;
            if (D_800E14B0[arg0]) on = lev != 0;
        }
        if (k == 1) {
            on = 0;
            sprintf(D_80054B6C, D_8005B8D4, race_get_player_driver_name(race_get_current_turn() + arg0));
            val = mine;
            if (D_800E14D0[arg0]) on = lev != 0;
        }
        if (k == 2) {
            sprintf(D_80054B6C, D_8005B8FC, text_get_string(0x84), D_800E14A0);
            val = D_800D71DC;
            on = 0;
            if (D_800E1470[arg0]) on = lev != 0;
        }
        if (k == 3) {
            sprintf(D_80054B6C, D_8005B8D4, text_get_string(0xA5));
            val = race_get_lap_time(arg0, race_get_last_checkpoint_lap(arg0));
            on = 0;
            if (D_800E14CC[arg0]) on = lev != 0;
        }
        base = D_800D7218;
        if (on) {
            if (lev >= 4) {
                c.r = 0xFF;
                c.g = 0xFF;
                c.b = 0xFF;
                c.a = D_800D7238.a;
            } else {
                c.r = base.r + (0xFF - base.r) * lev / 3;
                c.g = base.g + (0xFF - base.g) * lev / 3;
                c.b = base.b + (0xFF - base.b) * lev / 3;
                c.a = base.a + (D_800D7238.a - base.a) * lev / 3;
            }
        } else {
            c = base;
        }
        gfx_draw_color_box(D_80049A00->ot, &r, &c, 0);
        y = arg1->y + Add1(step * row) + ((D_80049A00->h * 0x1B32) >> 16);

         text_draw_string(font, D_80054B6C, arg1->x + ((D_80049A00->w * 0xF95) >> 16), y, &D_800D7214, 0x21);
        
        if (val) {
            hud_draw_time(val, w7, w7, (arg1->x << 16) | 0x51E4, math_div_fixed((y - 1) << 16, D_80049A00->h << 16), &D_800D7214, 0x24, 0, 0);
        } else {
            hud_draw_time(-1, w7, w7, (arg1->x << 16) | 0x51E4, math_div_fixed((y - 1) << 16, D_80049A00->h << 16), &D_800D7214, 0x24, 0, 0);
        }
        r.y += step;
    }
}
