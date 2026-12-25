/* race_get_split_time_by_place - Gives the time set by whoever holds a given place at a timing point, in hundredths of a second. */
typedef int s32; typedef signed char s8; typedef unsigned char u8;
typedef struct {
    u8 pad[0x154];
    s8 sel[10][16];
    u8 pad1F4[0xC];
    s32 id[10][16];
} S;
extern S D_800E26EC;
void race_time_to_hundredths(s32);

void race_get_split_time_by_place(s32 arg0, s32 arg1) {
    race_time_to_hundredths(D_800E26EC.id[arg1][D_800E26EC.sel[arg1][arg0]]);
}
