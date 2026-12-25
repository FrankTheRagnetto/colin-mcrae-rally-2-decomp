/* replay_reset_recording_slots - Empties the ten recording places, five for runs made in the race and five for ready-made ones, and links them in one list. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
extern s32 D_800E14D4;
extern s32 D_800E14E4[5];
extern s32 D_800E14F8;
extern s32 D_800E1504[5];
extern s32 *D_800E1524[10];

void replay_reset_recording_slots(void) {
    s32 i; s32 j; s32 **t; s32 **p;

    D_800E14D4 = 0;
    for (i = 0; i < 5; i++) {
        D_800E14E4[i] = 0;
        D_800E1524[i] = &D_800E14E4[i];
    }
    D_800E14F8 = 0;
    for (i = 0; i < 5; i++) { j = i + 5;
        D_800E1504[i] = 0;
        D_800E1524[j] = &D_800E1504[i];
    }
}

