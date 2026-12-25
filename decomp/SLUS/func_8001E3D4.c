/* save_is_player_guest - Tells whether a player is a guest whose progress is not kept; everyone counts as a guest in the knock-out challenge. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u32 w; u8 pad[0x2C]; } S;
extern S D_8004E050[];
u8 race_get_game_mode();

s32 save_is_player_guest(u8 arg0) {
    S *base = D_8004E050; S *p;
    p = (S *)(arg0 * 0x30 + (u32)base);
    if (((p->w >> 18) & 0xF) != 0xF) {
        if (race_get_game_mode(arg0) == 4) {
            return 1;
        }
        return (p->w >> 26) & 1;
    }
    return 0;
}
