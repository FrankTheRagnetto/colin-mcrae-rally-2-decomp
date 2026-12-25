/* trk_get_stage_info - Finds the information card of a stage, which holds its length and its road surfaces. (a best reading, not sure) */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad0[0x24]; } Cell;
extern Cell D_80074EFC[][11];

Cell *trk_get_stage_info(s32 arg0, s32 arg1) {
    return &D_80074EFC[arg0][arg1];
}
