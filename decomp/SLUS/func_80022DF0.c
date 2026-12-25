/* race_load_record_splits - When a stage loads, copies the record's checkpoint times to where the race can compare with them, and resets the session's best time to one hour. */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 f0, f4, f8, fC, f10, f14; } Sel;
typedef struct { u8 p0[0x914]; u16 a[11][11][10]; } Rec1;
typedef struct { u8 p0[0x1258]; u16 b[8][3][6]; } Rec2;
extern Sel D_80050584;
extern s32 D_800505D4[];
extern s32 D_800505FC;
void *save_get_records_table(void);
u8 race_has_stored_records(void);
u8 race_is_arcade(void);
void race_refresh_record_selection(void);

void race_load_record_splits(void) {
    void *r;
    s32 i;

    r = save_get_records_table();
    if (race_has_stored_records()) {
        race_refresh_record_selection();
        for (i = 0; i < 10; i++) {
            if (race_is_arcade()) {
                D_800505D4[i] = ((Rec2 *)r)->b[D_80050584.f14][D_80050584.fC][i];
            } else {
                D_800505D4[i] = ((Rec1 *)r)->a[D_80050584.f8][D_80050584.fC][i];
            }
        }
        if (race_is_arcade()) {
            i = 5;
            while (--i >= 0) {
            }
        }
    }
    D_800505FC = 0x57E40;
}
