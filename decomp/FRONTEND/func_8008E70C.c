/* save_load_championship - Reads a championship in progress from the memory card and puts it all back: players, cars and their damage, set-ups, points, weather, rally and stage reached. It also reopens the rallies already unlocked. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u32 a : 3, b : 3, c : 2, d : 2, e : 3; } Cfg;
typedef struct { u32 w0; u32 lo : 21, cpu : 1; u32 w2; } Ent;
typedef struct { u8 p[0x148]; } Big;
typedef struct { u8 p[7]; } Seven;
typedef struct { u8 p[0x14]; } Keys;
typedef struct { s32 w[40]; } Blk1;
typedef struct { s32 w[20]; } Blk2;
typedef struct { u32 a : 6, flag : 1, b : 7; s32 v; } SOpt;
typedef struct { u32 a : 6, b : 7; s32 v; } Opt;
typedef struct {
    u8 p0[0x10];
    u32 a : 7, b : 3, c : 4, d : 1;
    SOpt opt[16];
    Cfg cfg[4];
    Ent ent[4];
    Big big[4];
    Seven sev[4];
    Blk1 blk1;
    Blk2 blk2;
    Keys k0, k1, k2;
    s32 lang : 8; u32 x : 5, y : 5, z : 14;
    u8 vol[16];
    u8 p750[8];
} Save;
typedef struct { u8 p0[0x10]; Ent ent; u8 p1C[0x3C]; Cfg cfg; } Car;
typedef struct { u32 p : 8, a : 4, b : 4, c : 4; } Prog;
extern Save *D_800A492C;
extern char D_80054B6C[];
extern char D_8005B5D8[], D_8005B608[], D_8005B610[], D_8005B620[], D_8005B63C[], D_8005B644[], D_8005B664[];
extern char D_8005B68C[], D_8005B6B8[], D_8005B6E0[], D_8005B714[], D_8005B73C[];
Prog *save_get_unlock_progress(void);
s32 race_get_player_count(void);
s32 race_get_difficulty(void);
void save_give_car_to_player(s32, s32);
Car *save_get_player_profile(s32);
Opt *race_get_start_entry(s32);
Blk1 *track_get_stage_weather(s32);
s32 track_get_rally(void);
void trk_set_rally(s32);
void trk_set_prepared_rally(s32);
void trk_set_stage(s32);
Blk2 *trk_get_stage_forecast(s32);
Keys *trk_get_stage_fog_flag(s32);
Keys *trk_get_forecast_fog_flag(s32);
Big *car_get_carried_state(s32);
Seven *car_get_player_setup(s32);
Keys *trk_get_stage_temperature(s32);
void race_set_championship_wins(s32, s32);
s32 sprintf(char *, char *, ...);
void *sys_alloc_memory(s32);
void sys_free_memory(void *);
void puts(char *);
s32 save_load_game_from_slot(char *, s32, void *, s32, s32, s32);
void race_set_player_count(s32);
void race_set_game_mode(s32);
void race_set_difficulty(s32);
void race_set_taking_turns(s32);
void race_enter_human_player(u8, s32);
void race_restore_standings(void);
s32 save_load_profile_for_driver(s32, Ent *);
s32 save_use_profile_in_memory(s32, Ent *);
void save_assign_profile_slot(s32, s32);
void save_reset_player_profile(s32);
void save_set_player_auto_gears(u8, s32);
void race_set_duel_rules_on(s32);
void menu_stop_showing_frames(void);
s32 menu_get_active_pad(void);
#define LOAD(i) \
    save_get_player_profile(i)->cfg.d = D_800A492C->cfg[i].d; \
    save_get_player_profile(i)->cfg.b = D_800A492C->cfg[i].b; \
    save_get_player_profile(i)->cfg.e = D_800A492C->cfg[i].e; \
    save_get_player_profile(i)->cfg.c = D_800A492C->cfg[i].c; \
    save_get_player_profile(i)->cfg.a = D_800A492C->cfg[i].a; \
    *car_get_carried_state(i) = *(i + D_800A492C->big); \
    *car_get_player_setup(i) = *(i + D_800A492C->sev); \
    done[i] = 1
#define UP(f) if (prog->f < (u8)track_get_rally() + 1) prog->f = (u8)track_get_rally() + 1

static __inline__ void CpK(Keys *a, Keys *b) { *a = *b; }
static __inline__ void Cp(Big *a, Big *b) { *a = *b; }
s32 save_load_championship(void) {
    u8 done[4];
    char name[32];
    s32 i, h;
    u8 ok;
    Prog *prog;

    h = menu_get_active_pad();
    D_800A492C = sys_alloc_memory(0x758);
    if (D_800A492C) {
        sprintf(D_80054B6C, D_8005B5D8, 0x758);
        puts(D_80054B6C);
        sprintf(name, D_8005B608, D_8005B610);
        if (!(u8)save_load_game_from_slot(name, -1, D_800A492C, 0, 0x758, h)) {
            puts(D_8005B620);
            sys_free_memory(D_800A492C);
            D_800A492C = 0;
        }
        puts(D_8005B63C);
        if (D_800A492C) {
            race_set_game_mode(D_800A492C->a);
            race_set_difficulty(D_800A492C->b);
            race_set_player_count(D_800A492C->c);
            race_set_taking_turns(D_800A492C->d);
            puts(D_8005B644);
            sprintf(D_80054B6C, D_8005B664, (u8)race_get_player_count());
            puts(D_80054B6C);
            for (i = 0; i < 4; i++) done[i] = 0;
            for (i = 0; i < (u8)race_get_player_count(); i++) {
                if (!done[i] && !D_800A492C->ent[i].cpu && (u8)save_use_profile_in_memory(i, &D_800A492C->ent[i])) {
                    sprintf(D_80054B6C, D_8005B68C, i, &D_800A492C->ent[i]);
                    puts(D_80054B6C);
                    LOAD(i);
                }
            }
            for (i = 0; i < (u8)race_get_player_count(); i++) {
                if (!done[i] && D_800A492C->ent[i].cpu) {
                    sprintf(D_80054B6C, D_8005B6B8, i, &D_800A492C->ent[i]);
                    puts(D_80054B6C);
                    save_assign_profile_slot(i, -1);
                    save_reset_player_profile(i);
                    race_enter_human_player(i, 1);
                    save_get_player_profile(i)->ent = *(i + D_800A492C->ent);
                    LOAD(i);
                }
            }
            for (i = 0; i < (u8)race_get_player_count(); i++) {
                if (!done[i]) {
                    sprintf(D_80054B6C, D_8005B6E0, i, &D_800A492C->ent[i]);
                    puts(D_80054B6C);
                    if (!(u8)save_load_profile_for_driver(i, &D_800A492C->ent[i])) break;
                    LOAD(i);
                }
            }
            ok = 1;
            for (i = 0; i < (u8)race_get_player_count(); i++) {
                if (!done[i]) {
                    sprintf(D_80054B6C, D_8005B714, i, &D_800A492C->ent[i]);
                    ok = 0;
                }
            }
            if (!ok) {
                sys_free_memory(D_800A492C);
                return 0;
            }
            puts(D_8005B73C);
            for (i = 0; i < 16; i++) {
                race_get_start_entry(i)->a = D_800A492C->opt[i].a;
                race_get_start_entry(i)->b = D_800A492C->opt[i].b;
                race_get_start_entry(i)->v = D_800A492C->opt[i].v;
            }
            for (i = 0; i < (u8)race_get_player_count(); i++) {
                save_set_player_auto_gears(i, D_800A492C->opt[i].flag);
                save_give_car_to_player(i, race_get_start_entry(i)->a);
            }
            for (i = 0; i < 16; i++) race_set_championship_wins(i, D_800A492C->vol[i]);
            *track_get_stage_weather(0) = D_800A492C->blk1;
            *trk_get_stage_forecast(0) = D_800A492C->blk2;
            *trk_get_stage_temperature(0) = D_800A492C->k0;
            *trk_get_stage_fog_flag(0) = D_800A492C->k1;
            *trk_get_forecast_fog_flag(0) = D_800A492C->k2;
            do { } while (0);
            trk_set_rally(D_800A492C->x);
            trk_set_stage(D_800A492C->y);
            trk_set_prepared_rally(D_800A492C->lang);
            race_restore_standings();
            sys_free_memory(D_800A492C);
            menu_stop_showing_frames();
            prog = save_get_unlock_progress();
            switch ((u8)race_get_difficulty()) {
            case 0:
                UP(a);
                break;
            case 1:
                UP(a);
                UP(b);
                break;
            case 2:
                UP(a);
                UP(b);
                UP(c);
                break;
            }
            race_set_duel_rules_on(0);
            return 1;
        }
    }
    return 0;
}
