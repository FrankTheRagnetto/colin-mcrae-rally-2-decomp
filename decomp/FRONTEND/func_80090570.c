/* menu_get_rally_record_code - Hands over the number code of a whole-rally record at one difficulty, so the rally records screen can print it. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 b[0x19]; } Name;
extern Name D_800A51D0[][3];

Name *menu_get_rally_record_code(s32 arg0, s32 arg1) {
    return &D_800A51D0[arg0][arg1];
}
