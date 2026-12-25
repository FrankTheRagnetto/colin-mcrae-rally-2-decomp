/* race_make_rival_split_times - Makes up the rivals' times at every timing point of the stage and sorts them, before the player drives. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef int s32;
typedef struct { s32 m[16]; } M;
typedef struct { s32 v[4]; } V;
typedef struct { s32 x0; u8 p4[0x150]; V v[10]; u8 pad[0xc]; M m[8]; } S;
extern S D_800E26EC;
s32 sys_alloc_memory(s32);
void race_split_sections_by_weather(s32); void race_blend_dry_wet_split_times(s32, s32); void race_randomise_rival_split_times(s32); void race_sum_rival_split_times(s32);
s32 race_get_final_split_number(void);
void race_sort_ranking(M *, V *, s32, s32, s32);
void sys_free_memory(s32);
void race_make_rival_split_times(s32 arg0) {
    s32 i, n, h;
    h = sys_alloc_memory(0x280);
    race_split_sections_by_weather(arg0);
    race_blend_dry_wet_split_times(arg0, h);
    race_randomise_rival_split_times(h);
    race_sum_rival_split_times(h);
    n = race_get_final_split_number();
    for (i = 0; i <= n; i++) {
        race_sort_ranking(&D_800E26EC.m[i], &D_800E26EC.v[i], 1, D_800E26EC.x0, 1);
    }
    sys_free_memory(h);
}
