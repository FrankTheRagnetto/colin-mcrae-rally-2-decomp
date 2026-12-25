/* save_reset_all_profiles - Wipes the four driver profiles, all starting places and what is known about the memory cards, giving each profile its default values, including a birthday of 1 January 1976. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct {
    u8 p0[0x14];
    u32 lo:8; u32 k:4; u32 b:4; u32 m:5; u32 n:1; u32 e:6; u32 f:4;
    u8 p18[0x34];
    u32 g:21; u32 h:11;
    u32 q0:5; u32 q:1; u32 q1:26;
    s32 f54;
    u8 p58[0x5F4];
} C;
extern s32 D_8004DA20[];
extern s32 D_8004E048[];
extern u8 D_8004E050[];
extern u8 D_8004E350[];
extern C D_8004E354[];
extern s32 D_8004FC84[];
extern Vec D_8004FC94[][15];
extern s32 D_8004FDFC[];
extern s32 D_8004FE04[];
void sys_fill_memory(void *, s32, s32);
void save_reset_player_camera(s32);
void save_detach_all_profiles(void);

void save_reset_all_profiles(void) {
    s32 i, j;

    sys_fill_memory(D_8004E354, 0, 0x1930);
    sys_fill_memory(D_8004E050, 0, 0x300);
    for (i = 0; i < 2; i++) {
        D_8004FDFC[i] = 0;
        D_8004DA20[i] = 0;
    }
    for (j = 0; j < 4; j++) {
        D_8004E350[j] = 0;
        D_8004FC84[j] = 0;
        D_8004E354[j].f54 = 4;
        D_8004E354[j].m = 1;
        D_8004E354[j].k = 1;
        D_8004E354[j].lo = 0x7E;
        D_8004E354[j].q = 1;
        D_8004E354[j].g = 0xF11;
        save_reset_player_camera(j);
    }
    save_detach_all_profiles();
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 15; j++) {
            sys_fill_memory(&D_8004FC94[i][j], 0, sizeof(Vec));
        }
        D_8004FE04[i] = 0;
        D_8004E048[i] = 0x8000;
    }
}
