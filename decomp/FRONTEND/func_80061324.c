/* race_backup_cheat_switches - Remembers which bonus cheats are on when the cheats page opens, so the player can back out without changing them. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 unk0[0x21]; u8 unk21; u8 unk22; u8 unk23; } Unk8004C64C;
extern Unk8004C64C D_8004C64C;

void race_backup_cheat_switches(void) {
    D_8004C64C.unk23 = D_8004C64C.unk21;
}
