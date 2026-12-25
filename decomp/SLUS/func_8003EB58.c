/* save_convert_title_letter - Turns one ordinary letter, digit or sign into the wide Japanese-style character code that the console's own memory card screen needs for a save's title. */
typedef int s32; typedef unsigned char u8; typedef unsigned short u16;
extern u16 D_8004B3D0[][2];
extern u16 D_8004B3DC[];

u16 save_convert_title_letter(u8 c) {
    s32 row = 0;
    u8 kind = 0;
    u16 r;

    if (c >= 0x20 && c <= 0x2F) {
        kind = 1;
    } else if (c >= 0x30 && c <= 0x39) {
        row = 0;
    } else if (c >= 0x3A && c <= 0x40) {
        kind = 0xB;
    } else if (c >= 0x41 && c <= 0x5A) {
        row = 1;
    } else if (c >= 0x5B && c <= 0x60) {
        kind = 0x25;
    } else if (c >= 0x61 && c <= 0x7A) {
        row = 2;
    } else if (c >= 0x7B && c <= 0x7E) {
        kind = 0x3F;
    } else {
        return 0;
    }
    if (kind != 0) {
        s32 base = 0x1F;
        r = D_8004B3DC[c - (kind + base)];
    } else {
        r = D_8004B3D0[row][0] + c - D_8004B3D0[row][1];
    }
    return r;
}
