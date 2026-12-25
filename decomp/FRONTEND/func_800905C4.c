/* menu_get_arcade_record_code - Hands over the number code of the best arcade championship result, by cup and by row, so the arcade records screen can print it. */
typedef unsigned char u8; typedef int s32;
extern u8 D_800A5480[][3][25];

u8 *menu_get_arcade_record_code(s32 arg0, s32 arg1) {
    return D_800A5480[arg0][arg1];
}
