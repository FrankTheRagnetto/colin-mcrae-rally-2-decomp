/* save_is_secret_name_active - Says whether one of the secret unlocks, switched on by typing a special player name, is active. */
typedef int s32;
extern s32 D_8004D9E4;

s32 save_is_secret_name_active(s32 arg0) {
    s32 bit = D_8004D9E4 & (1 << arg0);

    return bit != 0;
}
