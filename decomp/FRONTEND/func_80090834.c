/* menu_get_stage_surfaces - Gives the stage choice screen the list of road surfaces of a rally stage, each with its percentage, and how many there are. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u8 pad0[2]; u8 n; u8 pad3; s32 data[8]; } Cell;
extern Cell D_80098E84[][11];

u8 menu_get_stage_surfaces(s32 **arg0, s32 arg1, s32 arg2) {
    *arg0 = D_80098E84[arg1][arg2].data;
    return D_80098E84[arg1][arg2].n;
}
