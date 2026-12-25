/* save_get_arcade_lap_record - Gives the record lap time of the arcade circuit being raced, used on the race screen as the time to beat. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s32 unk0; u32 lo : 7; u32 v : 16; u32 hi : 9; } Rec;
typedef struct { Rec r[3]; } Row;
typedef struct { u8 pad[0x1210]; Row rows[1]; } Save;
typedef struct { s32 pad[3]; s32 unkC; s32 unk10; s32 unk14; } Sel;
extern Sel D_80050584;
Save *save_get_records_table(void);

s32 save_get_arcade_lap_record(void) {
    Row *row = &save_get_records_table()->rows[D_80050584.unk14];

    return row->r[D_80050584.unkC].v;
}
