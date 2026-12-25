/* trk_set_night - Marks the current stage as run at night or not. */
typedef unsigned int u32; typedef int s32;
typedef struct { s32 unk0[0x19C]; u32 unk670_0 : 4; u32 unk670_4 : 4; u32 unk670_8 : 1; u32 unk670_9 : 23; } Obj;
extern Obj D_8004FE54;
void trk_set_night(s32 arg0) {
    D_8004FE54.unk670_8 = arg0;
}
