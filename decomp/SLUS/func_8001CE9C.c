/* race_is_cheat_switched_on - Tells whether one of the bonus cheats is switched on in the menu. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 D_8004C66D;
s32 race_is_cheat_switched_on(s32 a) { s32 m = 1 << a; return (D_8004C66D & m) != 0; }
