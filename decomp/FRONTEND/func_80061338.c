/* race_restore_cheat_switches - Puts the bonus cheats back as they were when the cheats page opened, if the player leaves without confirming. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0x21]; u8 cur; u8 pad22; u8 saved; } Game;
extern Game D_8004C64C;

void race_restore_cheat_switches(void) {
    D_8004C64C.cur = D_8004C64C.saved;
}
