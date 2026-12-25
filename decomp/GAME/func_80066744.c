/* menu_is_race_display_open - Tells whether this player has the pause page for the race screen open, so that every on-screen item shows a sample while it is being chosen. */
typedef unsigned char u8; typedef int s32;
extern u8 D_800D6B48;
extern s32 D_800D6B4C;
extern u8 D_800D6B78;
extern u8 D_800D9C8C[];

s32 menu_is_race_display_open(s32 arg0) {
    if (D_800D6B48 != 0) {
        if (D_800D6B78 == arg0 && D_800D6B4C == (s32)D_800D9C8C) {
            return 1;
        }
        return 0;
    }
    return 0;
}
