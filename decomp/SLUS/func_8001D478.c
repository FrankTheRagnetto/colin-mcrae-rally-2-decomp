/* save_copy_standings_to_entries - Before a championship is saved, copies each competitor's championship points and total rally time into the list of starting places. */
typedef int s32; typedef unsigned int u32; typedef unsigned char u8;
typedef struct { u32 lo : 6; u32 tile : 7; u32 hi : 19; s32 val; u8 pad[0x28]; } E;
extern E D_8004E050[];
u8 race_get_player_count(void);
s32 race_get_championship_points(s32);
s32 race_get_rally_time(s32);

void save_copy_standings_to_entries(void) {
    s32 i;
    s32 k;
    s32 slot;
    s32 n;
    s32 cnt;

    for (i = 0; i < race_get_player_count(); i++) {
        slot = i;
        n = 0xF - slot;
        D_8004E050[slot].tile = race_get_championship_points(n);
        D_8004E050[slot].val = race_get_rally_time(n);
    }
    cnt = 0x10 - race_get_player_count();
    for (k = 0; k < cnt; k++) {
        slot = race_get_player_count() + k;
        D_8004E050[slot].tile = race_get_championship_points(k);
        D_8004E050[slot].val = race_get_rally_time(k);
    }
}
