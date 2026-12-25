/* save_read_card_data - Reads game data from a file on the memory card, skipping the title and icon at the front. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern u8 D_8005A644[];
s32 save_check_card(s32);
void MemCardClose(void);
s32 MemCardOpen(s32, s32, s32);
void MemCardReadData(void *, s32, s32);
void MemCardSync(s32, s32, s32 *);

s32 save_read_card_data(s32 arg0, s32 arg1, void *arg2, u16 arg3, u16 arg4) {
    s32 r = 0;
    u16 n = arg4;
    s32 dev = ((arg1 & 1) << 4) | (arg1 >> 1);

    if (arg0 == 0) return 0x8000;
    if ((r = save_check_card(arg1)) != 0) return r;
    if ((r = MemCardOpen(dev, arg0, 1)) != 0) return r;
    MemCardReadData(D_8005A644, 0, 0x200);
    MemCardSync(0, 0, &r);
    if (r == 0) {
        if (arg2 == NULL) {
            MemCardClose();
            return 0;
        }
        if (n == 0) {
            n = (D_8005A644[3] << 13) - 0x200;
        } else {
            n = (arg4 + 0x7F) & 0xFF80;
        }
        MemCardReadData(arg2, arg3 + 0x200, n);
        MemCardSync(0, 0, &r);
    }
    MemCardClose();
    return r;
}
