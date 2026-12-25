/* save_check_settings_file - Checks that a settings file read from the memory card is really one of this game's and is not damaged. */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 magic, size, a, b; u8 p10[0x1390]; s32 na, nb; } S;

s32 save_check_settings_file(S *arg0) {
    if (arg0->magic == 0x426C15B2 && arg0->size == 0x13A8 && arg0->a == ~arg0->na && arg0->b == ~arg0->nb) {
        return 1;
    }
    return 0;
}
