/* save_toggle_secret_name - Flips one secret unlock when its special player name is typed, and tells whether it is now on. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad[0x1398]; s32 mask; } Save;
extern Save D_8004C64C;
u8 save_is_secret_name_active(s32);

s32 save_toggle_secret_name(s32 arg0) {
    u8 was = save_is_secret_name_active(arg0);

    D_8004C64C.mask ^= 1 << arg0;
    return was == 0;
}
