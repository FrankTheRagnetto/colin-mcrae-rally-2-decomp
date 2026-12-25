/* race_restore_standings - When a saved championship is loaded, rebuilds the points and rally-time tables from what was stored for each driver and sorts them. Human players go in the last places. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 lo : 6; u32 id : 7; u32 hi : 19; s32 col; s32 rest[10]; } Car;
extern Car D_8004E050[];
u8 race_get_player_count(void);
void race_set_championship_points(s32, s32);
void race_set_rally_time(s32, s32);
void race_rebuild_standings(void);

void race_restore_standings(void) {
    s32 i, k, n;

{ Car *b; s32 z, q; i = 0; z = 15; b = D_8004E050; lp: if (i < race_get_player_count()) { q = z - i; { Car *c = (Car *)(i * 48 + (u32)b); race_set_championship_points(q, c->id); race_set_rally_time(q, c->col); } i++; goto lp; } }
    n = 16 - race_get_player_count();
    for (k = 0; k < n; k++) {
        i = race_get_player_count() + k;
        race_set_championship_points(k, D_8004E050[i].id);
        race_set_rally_time(k, D_8004E050[i].col);
    }
    race_rebuild_standings();
}
