/* save_get_free_profile_name - Gives the name of the n-th profile in memory that nobody is using, to write it on the player menu. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 lo : 18; u32 car : 4; u32 hi : 10; u8 pad4[0x2C]; } Entry;
typedef struct { u8 pad0[0x10]; s8 name[4]; u32 b0 : 21; u32 off : 1; u32 b22 : 10; u8 pad18[0x634]; } Slot;
extern Entry D_8004E050[];
extern Slot D_8004E354[];

s8 *save_get_free_profile_name(s32 arg0) {
    u8 taken[4];
    u32 i, j;
    s32 n;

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
        if (!taken[i] && D_8004E354[i].name[0] && !D_8004E354[i].off) {
            if (n == arg0) return D_8004E354[i].name;
            n++;
        }
    }
    return 0;
}
