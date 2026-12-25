/* menu_get_stage_record_code - Hands over the number code of a stage record, so the stage records screen can print it beside the time. */
typedef unsigned char u8; typedef int s32;
extern u8 D_800A4930[][11][25];

u8 *menu_get_stage_record_code(s32 arg0, s32 arg1) {
    return D_800A4930[arg0][arg1];
}
