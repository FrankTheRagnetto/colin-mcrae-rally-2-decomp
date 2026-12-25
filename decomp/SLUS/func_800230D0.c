/* race_clear_new_record_marks - Before each new race, clears the marks that say a stage record was just beaten, both each player's own and the shared one. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 a; u8 pad[9]; } S;
extern s32 D_80050584;
extern S D_80050604[];
extern u8 D_80050634;
u8 track_get_stage();

void race_clear_new_record_marks(void) {
    s32 i;

    for (i = 0; i < D_80050584; i++) {
        D_80050604[i].a = 0;
        if (!track_get_stage()) {
            D_80050604[i].a = 0;
        }
    }
    D_80050634 = 0;
    if (!track_get_stage()) {
        D_80050634 = 0;
    }
}
