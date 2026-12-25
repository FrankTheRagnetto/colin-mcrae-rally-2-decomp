/* save_poll_card_check - Looks whether the background check of a memory card slot has finished and, if so, hands over the result. */
typedef int s32; typedef unsigned char u8;
extern u8 D_80048B00[];
extern s32 D_8004B3CC;
extern u8 D_80054B6C[];
s32 MemCardSync(s32, s32, s32 *);
void sprintf(u8 *, u8 *, s32);

s32 save_poll_card_check(s32 *arg0) {
    s32 sp10 = 0;

    if (MemCardSync(1, 0, &sp10) != 1) {
        return 0;
    }
    sprintf(D_80054B6C, D_80048B00, D_8004B3CC);
    *arg0 = sp10;
    D_8004B3CC = -1;
    return 1;
}
