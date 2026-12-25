/* menu_get_stage_details - Finds the details of a rally stage for the choice screen, which takes from them the length, as a whole number and a decimal. (a best reading, not sure) */
typedef int s32; typedef unsigned char u8;
typedef struct { u8 b[0x24]; } E;
extern E D_80098E84[][11];

E *menu_get_stage_details(s32 arg0, s32 arg1) {
    return &D_80098E84[arg0][arg1];
}
