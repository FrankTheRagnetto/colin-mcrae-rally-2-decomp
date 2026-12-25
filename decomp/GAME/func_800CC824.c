/* race_get_competitor_at_split - Tells which competitor holds a given place at a timing point, or says nobody if fewer have a time there yet. */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad0[0x14]; s8 list[30][16]; s8 count[30]; } Table;
extern Table D_800E26EC;

s32 race_get_competitor_at_split(s32 arg0, s32 arg1) {
    if (arg0 >= D_800E26EC.count[arg1]) {
        return -1;
    }
    return D_800E26EC.list[arg1][arg0];
}
