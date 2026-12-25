/* save_format_card_slot - Formats the memory card in a slot, but only if the check says it is not formatted yet. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
extern u8 D_8004B3C4[];
s32 save_check_card(void);
s32 MemCardFormat(s32);

s32 save_format_card_slot(s32 arg0) {
    s32 ch = ((arg0 & 1) << 4) | (arg0 >> 1);
    s32 r = save_check_card();

    if (r != 4 && (r != 0 || D_8004B3C4[arg0] != 0)) return r;
    r = MemCardFormat(ch);
    if (r == 0) D_8004B3C4[arg0] = 1;
    return r;
}

