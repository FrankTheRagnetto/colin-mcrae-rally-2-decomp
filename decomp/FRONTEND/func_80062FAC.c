/* save_use_profile_in_memory - When a saved championship is resumed, looks whether a driver's profile is already in memory and, if so, gives it to the player without asking for the memory card. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct {
    u32 b0 : 8;
    u32 b8 : 4;
    u32 b12 : 4;
    u32 b16 : 5;
    u32 b21 : 1;
    u32 b22 : 6;
    u32 b28 : 4;
} Bits;
typedef struct { u8 pad0[0x10]; s32 name; Bits bits; u8 pad18[0x634]; } Slot;
typedef struct { s32 name; Bits bits; } Key;
typedef struct { u32 lo : 13; u32 b13 : 1; u32 mid : 4; u32 slot : 4; u32 b22 : 4; u32 b26 : 1; u32 hi : 5; u8 pad[0x2C]; } Entry;
extern Entry D_8004E050[];
extern Slot D_8004E354[];
s32 strcmp(s32 *, s32 *);

u8 save_use_profile_in_memory(s32 arg0, Key *arg1) {
    u8 ret = 0;
    s32 found = -1;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (strcmp(&D_8004E354[i].name, &arg1->name) == 0
            && D_8004E354[i].bits.b16 == arg1->bits.b16
            && D_8004E354[i].bits.b8 == arg1->bits.b8
            && D_8004E354[i].bits.b0 == arg1->bits.b0
            && D_8004E354[i].bits.b12 == arg1->bits.b12
            && D_8004E354[i].bits.b22 == arg1->bits.b22
            && !D_8004E354[i].bits.b21) {
            found = i;
            break;
        }
    }
    if (found != -1) {
        D_8004E050[arg0].slot = found;
        D_8004E050[arg0].b13 = 1;
        D_8004E050[arg0].b26 = 0;
        ret = 1;
    }
    return ret;
}
