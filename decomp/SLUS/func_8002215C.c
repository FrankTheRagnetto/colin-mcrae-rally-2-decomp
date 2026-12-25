/* save_store_best_lap - Stores a player's lap time in their own record book if it is their fastest in that arcade race. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 a : 6; u32 b : 1; u32 set : 1; u32 c : 5; u32 rest : 19; u32 time; } E;
typedef struct { u8 pad[0x4BC]; E e[1][3]; } T;
typedef struct { s32 unk0, unk4, unk8, unkC, unk10, unk14; } G;
typedef struct { u8 pad[0x20]; u32 time; } R;
extern G D_80050584;
s32 race_get_player_car(u8);
s32 race_get_player_gearbox(u8);
void save_mark_profile_changed(s32);
R *race_get_player_results(s32);
T *save_get_player_records(s32);
void save_copy_lap_time(u32 *, u32 *);
s32 rand(void);

s32 save_store_best_lap(s32 arg0) {
    T *t = save_get_player_records(arg0);
    R *r = race_get_player_results(arg0);
    s32 ret = 0;
    u32 *p = &r->time;
    E *e = &t->e[D_80050584.unk14][D_80050584.unkC];
    u32 *q = &e->time;

    if (p != 0 && (*p < e->time || !e->set)) {
        e->set = 1;
        e->c = rand();
        save_copy_lap_time(q, p);
        e->a = race_get_player_car(arg0);
        e->b = race_get_player_gearbox(arg0);
        save_mark_profile_changed(arg0);
        ret = 1;
    }
    return ret;
}
