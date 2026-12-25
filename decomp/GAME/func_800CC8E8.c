/* race_get_stage_time_by_place - Gives the finishing time of whoever holds a given place on the stage, in hundredths of a second, or -1 for a place beyond the sixteenth. */
typedef int s32; typedef unsigned int u32; typedef signed char s8; typedef unsigned char u8;
typedef struct {
    u8 pad[0x154];
    s8 sel[10][16];
    u8 pad1F4[0xC];
    s32 id[10][16];
} S;
extern S D_800E26EC;
s32 race_time_to_hundredths(s32);
s32 race_get_final_split_number(void);

s32 race_get_stage_time_by_place(u32 arg0) {
    s32 k;

    if (arg0 >= 0x10) {
        return -1;
    }
    k = race_get_final_split_number();
    return race_time_to_hundredths(D_800E26EC.id[k][D_800E26EC.sel[k][arg0]]);
}
