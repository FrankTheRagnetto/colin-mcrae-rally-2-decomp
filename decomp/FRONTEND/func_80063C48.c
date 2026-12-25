/* save_count_free_profiles - Counts the player profiles that are in memory but not taken by anyone in the current game, so the menu can offer them. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 lo : 18; u32 car : 4; u32 hi : 10; u8 pad4[0x2C]; } Entry;
typedef struct { u8 pad0[0x10]; s8 used; u8 pad11[3]; u32 b0 : 21; u32 off : 1; u32 b22 : 10; u8 pad18[0x634]; } Slot;
extern Entry D_8004E050[];
extern Slot D_8004E354[];

u32 save_count_free_profiles(void) {
    u8 taken[4];
    u32 i, j, n;

    n = 0;
    for (i = 0; i < 4; i++) {
        taken[i] = 0;
        for (j = 0; j < 4; j++) {
            if (D_8004E050[j].car == i) {
                taken[i] = 1;
                break;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (!taken[i] && D_8004E354[i].used && !D_8004E354[i].off) n++;
    }
    return n;
}
