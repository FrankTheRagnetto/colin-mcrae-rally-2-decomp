/* race_apply_allowed_cheats - Before a race, works out which of the switched-on bonus cheats may work: only one in the demo, the first rally mode and the knockout; three in arcade races with rivals; all in the other modes. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad0[0x21]; u8 avail; u8 mask; } Setup;
extern Setup D_8004C64C;
u8 race_get_game_mode(void);
u8 sys_is_attract_demo(void);

void race_apply_allowed_cheats(void) {
    if (sys_is_attract_demo() || !race_get_game_mode() || race_get_game_mode() == 4) {
        D_8004C64C.mask = D_8004C64C.avail & 4;
    } else if (race_get_game_mode() == 5 || race_get_game_mode() == 6) {
        D_8004C64C.mask = D_8004C64C.avail & 0xD;
    } else {
        D_8004C64C.mask = D_8004C64C.avail;
    }
}
