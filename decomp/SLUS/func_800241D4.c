/* race_reset_rally_standings - Clears the overall rally table: every one of the 16 competitors back to zero time. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u8 id[0x20]; s32 val[16]; } S;
extern S D_800506C0;

void race_reset_rally_standings(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        D_800506C0.val[i] = 0;
        D_800506C0.id[i] = i;
    }
}

