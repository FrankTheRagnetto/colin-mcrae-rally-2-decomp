/* save_detach_used_profiles - On return from a race, frees every starting place that has a profile attached, so that players choose again. */
typedef int s32; typedef unsigned int u32;
typedef struct { u32 lo : 13; u32 b13 : 1; u32 mid : 4; u32 n18 : 4; u32 hi : 10; s32 pad[11]; } Rec30;
extern Rec30 D_8004E050[];

void save_detach_used_profiles(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (D_8004E050[i].n18 != 0xF) {
            D_8004E050[i].n18 = 0xF;
            D_8004E050[i].b13 = 0;
        }
    }
}
