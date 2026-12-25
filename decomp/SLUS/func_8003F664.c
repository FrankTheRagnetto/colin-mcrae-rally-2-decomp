/* save_check_file_exists - Checks whether a named file is on the memory card, by opening and closing it. */
typedef int s32; typedef unsigned char u8;
extern u8 D_80048B00[];
extern u8 D_80054B6C[];
s32 save_check_card(s32);
s32 MemCardOpen(s32, s32, s32);
void sprintf(u8 *, u8 *, s32);
void MemCardClose(void);

s32 save_check_file_exists(s32 arg0, s32 arg1) {
    s32 chan = ((arg1 & 1) << 4) | (arg1 >> 1);
    s32 r;

    if (arg0 == 0) {
        return 0x8000;
    }
    r = save_check_card(arg1);
    if (r != 0) {
        return r;
    }
    r = MemCardOpen(chan, arg0, 1);
    if (r == 0) {
        MemCardClose();
        return 0;
    }
    sprintf(D_80054B6C, D_80048B00, arg1);
    return r;
}
