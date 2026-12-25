/* snd_reset_engine_sounds - Sets up the engine sounds for a new stage: full volume, no sound playing yet for any car, and the tables that link revs and speed to pitch and loudness. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u32 b0 : 3; u32 mode : 7; u32 b10 : 22; } M;
typedef struct { u8 p[0xC]; u8 *a, *b; u8 d[1]; } T;
extern M D_8004C660;
extern T D_800D73A8, D_800D73FC, D_800D7590, D_800D7724;
extern s32 D_800E1C44[], D_800E1C54[], D_800E1C5C[], D_800E1C64[], D_800E1C6C[], D_800E1C74[], D_800E1C7C[], D_800E1C84[], D_800E1C8C[], D_800E1C94[], D_800E1C9C[], D_800E1CA4[], D_800E1CAC[], D_800E1CB4[], D_800E1CBC[], D_800E1CC4[];
extern s8 D_800E1CD4[], D_800E1CD6[];
extern s32 D_800E1CEC[];
u8 race_get_view_count(void);
u8 race_is_super_special_stage(void);
void snd_set_master_volume(s32);
s32 race_get_stopwatch(s32);
s32 snd_free_engine_bank(void);
void sys_register_cleanup(s32 (*)(void), s32);
void snd_reset_engine_sounds(void) {
    s32 i, extra;
    D_800E1CEC[0] = 0x200;
    D_800E1CEC[1] = 0x200;
    snd_set_master_volume(0x10000);
if (race_get_view_count() == 1 && race_is_super_special_stage() && D_8004C660.mode != 3) extra = 1; else extra = 0;
    for (i = 0; i < race_get_view_count() + extra; i++) {
        D_800E1C94[i] = 0;
        D_800E1C9C[i] = 0;
        D_800E1CA4[i] = 0;
        D_800E1CB4[i] = -1;
        D_800E1CAC[i] = -1;
        D_800E1CBC[i] = race_get_stopwatch(i);
        D_800E1CC4[i] = -1;
        D_800E1C54[i] = -1;
        D_800E1C5C[i] = -1;
        D_800E1C64[i] = -1;
        D_800E1C6C[i] = -1;
        D_800E1C74[i] = -1;
        D_800E1C7C[i] = -1;
        D_800E1C84[i] = -1;
        D_800E1C8C[i] = -1;
        D_800E1CD4[i] = 0;
        D_800E1CD6[i] = 0;
    }
    for (i = 0; i < 2; i++) D_800E1C44[i] = -1;
    D_800D73A8.a = (u8 *)&D_800D73A8 + 0x14;
    D_800D73A8.b = (u8 *)&D_800D73A8 + 0x3E;
    D_800D73FC.a = (u8 *)&D_800D73FC + 0x14;
    D_800D73FC.b = (u8 *)&D_800D73FC + 0x112;
    D_800D7590.a = (u8 *)&D_800D7590 + 0x14;
    D_800D7590.b = (u8 *)&D_800D7590 + 0x112;
    D_800D7724.a = (u8 *)&D_800D7724 + 0x14;
    D_800D7724.b = (u8 *)&D_800D7724 + 0x198;
    sys_register_cleanup(snd_free_engine_bank, 0);
}
