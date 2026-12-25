/* save_set_profile_date - Stores the day, month and year entered by a player in their profile; most likely the date of birth. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u32 lo : 18; u32 slot : 4; u32 hi : 10; u8 pad[0x2C]; } P;
typedef struct { u8 pad[0x14]; u32 a : 8; u32 b : 4; u32 c : 4; u32 d : 5; u32 e : 11; u8 pad2[0x634]; } S;
extern P D_8004E050[];
extern S D_8004E354[];

void save_set_profile_date(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    D_8004E354[D_8004E050[arg0].slot].d = arg1;
    D_8004E354[D_8004E050[arg0].slot].b = arg2;
    D_8004E354[D_8004E050[arg0].slot].a = arg3;
}

