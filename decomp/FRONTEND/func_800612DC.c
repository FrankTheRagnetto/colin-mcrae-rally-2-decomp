/* race_set_cheat_switch - Turns one of the eight bonus cheats on or off in the settings, as chosen on the cheats page. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad0[0x21]; u8 unk21; } Glob;
extern Glob D_8004C64C;

void race_set_cheat_switch(s32 arg0, u8 arg1) {
    s32 bit = 1 << arg0;

    if (arg1) {
        D_8004C64C.unk21 |= bit;
    } else {
        D_8004C64C.unk21 &= ~bit;
    }
}
