/* race_set_lap_count - Stores the number of laps chosen in the menu. */
typedef unsigned int u32; typedef int s32;
typedef struct { s32 unk0[0x19C]; u32 unk670_0 : 4; u32 unk670_4 : 4; u32 unk670_8 : 24; } Obj;
extern Obj D_8004FE54;
void race_set_lap_count(s32 arg0) {
    D_8004FE54.unk670_4 = arg0;
}
