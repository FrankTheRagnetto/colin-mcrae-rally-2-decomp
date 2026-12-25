/* save_start_card_check - Starts checking one memory card slot in the background, so the menu keeps moving meanwhile. */
typedef int s32;
extern s32 D_8004B3CC;
s32 MemCardExist();

s32 save_start_card_check(s32 arg0) {
    if (MemCardExist(((arg0 & 1) << 4) | (arg0 >> 1)) == 1) {
        D_8004B3CC = arg0;
        return 1;
    }
    return 0;
}
