/* save_write_championship - Collects everything about the championship in progress (mode, players, results, car damage, set-ups, weather, current stage) and opens the memory card screen to save it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { u32 a:7, b:3, c:4, d:1, rest:17; } Head;
typedef struct { u32 a:6, b:1, c:7, rest:18; s32 v; } Slot;
typedef struct { u32 a:3, b:3, c:2, d:2, e:3, rest:19; } Opt;
typedef struct { u8 b[0x148]; } Pads;
typedef struct { u8 b[7]; } Seven;
typedef struct { s32 w[40]; } Tab40;
typedef struct { s32 w[20]; } Tab20;
typedef struct { u8 b[20]; } Name;
typedef struct { s32 a:8, b:5, c:5, rest:14; } Snd;
typedef struct { u32 a:6, c:7, rest:19; s32 v; } Car;
typedef struct { u8 pad0[0x10]; V x10; u8 pad1C[0x3C]; Opt x58; } Prof;
typedef struct {
    s32 magic, size, ck1, ck2;
    Head head;
    Slot slot[16];
    Opt opt[4];
    V vec[4];
    Pads pads[4];
    Seven seven[4];
    Tab40 t610;
    Tab20 t6B0;
    Name n700, n714, n728;
    Snd snd;
    s8 x740[16];
    s32 nck1, nck2;
} Save;
extern Save D_8007CE8C;
extern u8 D_80054B6C[];
extern u8 D_8005B710[];
extern u8 D_8005B738[];
extern u8 D_8005B740[];
extern u8 D_8005B750[];
extern u8 D_8005B770[];
extern u8 D_8007CE4C[];
extern u8 D_8007CE6C[];
u8 race_get_player_count(void);
s32 race_get_game_mode(void);
s32 race_get_difficulty(void);
u8 race_is_taking_turns(void);
void save_copy_standings_to_entries(void);
s32 race_get_player_gearbox(u8);
Prof *save_get_player_profile(s32);
Car *race_get_start_entry(s32);
Tab40 *track_get_stage_weather(s32);
s32 track_get_rally(void);
s8 trk_get_prepared_rally(void);
s32 track_get_stage(void);
Tab20 *trk_get_stage_forecast(s32);
Name *trk_get_stage_fog_flag(s32);
Name *trk_get_forecast_fog_flag(s32);
Pads *car_get_carried_state(s32);
Seven *car_get_player_setup(s32);
Name *trk_get_stage_temperature(s32);
s8 race_get_championship_wins(s32);
void sprintf();
void puts(u8 *);
u32 pad_get_connected_mask(void);
s32 rand(void);
void save_run_progress_screen(u8 *, s32, Save *, s32, s32, u8 *, s32);
s32 menu_get_service_player(void);



s32 save_write_championship(void) {
    s32 i, flag, size;
    Save *p;

    save_copy_standings_to_entries();
    D_8007CE8C.head.a = race_get_game_mode();
    D_8007CE8C.head.b = race_get_difficulty();
    D_8007CE8C.head.c = race_get_player_count();
    D_8007CE8C.head.d = race_is_taking_turns();
    for (i = 0; i < race_get_player_count(); i++) {
        D_8007CE8C.slot[i].b = race_get_player_gearbox(i);
    }
    for (i = 0; i < 16; i++) {
        D_8007CE8C.slot[i].a = race_get_start_entry(i)->a;
        D_8007CE8C.slot[i].c = race_get_start_entry(i)->c;
        D_8007CE8C.slot[i].v = race_get_start_entry(i)->v;
    }
    for (i = 0; i < 16; i++) {
        D_8007CE8C.x740[i] = race_get_championship_wins(i);
    }
    for (i = 0; i < race_get_player_count(); i++) {
        D_8007CE8C.opt[i].d = save_get_player_profile(i)->x58.d;
        D_8007CE8C.opt[i].b = save_get_player_profile(i)->x58.b;
        D_8007CE8C.opt[i].e = save_get_player_profile(i)->x58.e;
        D_8007CE8C.opt[i].c = save_get_player_profile(i)->x58.c;
        D_8007CE8C.opt[i].a = save_get_player_profile(i)->x58.a;
        __builtin_memcpy(&D_8007CE8C.vec[i], &save_get_player_profile(i)->x10, sizeof(V));
        __builtin_memcpy(&D_8007CE8C.pads[i], car_get_carried_state(i), sizeof(D_8007CE8C.pads[i]));
        __builtin_memcpy(&D_8007CE8C.seven[i], car_get_player_setup(i), sizeof(D_8007CE8C.seven[i]));
    }
    __builtin_memcpy(&D_8007CE8C.t610, track_get_stage_weather(0), sizeof(D_8007CE8C.t610));
    __builtin_memcpy(&D_8007CE8C.t6B0, trk_get_stage_forecast(0), sizeof(D_8007CE8C.t6B0));
    __builtin_memcpy(&D_8007CE8C.n700, trk_get_stage_temperature(0), sizeof(D_8007CE8C.n700));
    __builtin_memcpy(&D_8007CE8C.n714, trk_get_stage_fog_flag(0), sizeof(D_8007CE8C.n714));
    __builtin_memcpy(&D_8007CE8C.n728, trk_get_forecast_fog_flag(0), sizeof(D_8007CE8C.n728));
    D_8007CE8C.snd.b = track_get_rally();
    D_8007CE8C.snd.c = track_get_stage();
    D_8007CE8C.snd.a = trk_get_prepared_rally();
    flag = 0;
    p = &D_8007CE8C;
    size = sizeof(Save);
    if (menu_get_service_player() == 1 && pad_get_connected_mask() >= 2) {
        flag = !race_is_taking_turns();
    }
    D_8007CE8C.magic = 0x1A2B3C4D;
    D_8007CE8C.size = sizeof(Save);
    D_8007CE8C.ck1 = ((rand() << 20) ^ (rand() << 10) ^ rand()) | 0xAA000000;
    D_8007CE8C.ck2 = ((rand() << 20) ^ (rand() << 10) ^ rand()) | 0x69000000;
    D_8007CE8C.nck1 = ~D_8007CE8C.ck1;
    D_8007CE8C.nck2 = ~D_8007CE8C.ck2;
    sprintf(D_80054B6C, D_8005B710, size);
    puts(D_80054B6C);
    sprintf(D_8007CE4C, D_8005B738, D_8005B740);
    sprintf(D_8007CE6C, D_8005B750);
    save_run_progress_screen(D_8007CE4C, -1, p, 0, size, D_8007CE6C, flag);
    puts(D_8005B770);
    return 1;
}
