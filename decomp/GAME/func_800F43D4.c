/* menu_write_arcade_track_name - Writes the name of an arcade race's track into the shared text buffer, or INVALID when the number is not one of the eight known. (a best reading, not sure) */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
extern u8 D_80054B6C[];
extern u8 D_8005B884[];
u8 *text_get_string(s32);
void sprintf(u8 *, u8 *);
void menu_write_arcade_track_name(s32 arg0, u32 arg1) {
    switch (arg1) {
    case 0: sprintf(D_80054B6C, text_get_string(6)); break;
    case 1: sprintf(D_80054B6C, text_get_string(3)); break;
    case 2: sprintf(D_80054B6C, text_get_string(1)); break;
    case 3: sprintf(D_80054B6C, text_get_string(4)); break;
    case 4: sprintf(D_80054B6C, text_get_string(0)); break;
    case 5: sprintf(D_80054B6C, text_get_string(2)); break;
    case 6: sprintf(D_80054B6C, text_get_string(5)); break;
    case 7: sprintf(D_80054B6C, text_get_string(7)); break;
    default: sprintf(D_80054B6C, D_8005B884); break;
    }
}
