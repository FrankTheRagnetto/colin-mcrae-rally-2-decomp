/* snd_load_surface_bank - Loads from the disc the set of road and tyre sounds that suits the stage about to be driven, and works out where each surface's sounds sit in it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s8 a, b, c, d; s32 u4, u8_, uC, u10, u14, u18; } E;
extern u8 D_80054B6C[];
extern u8 D_8005BB14[];
extern s32 D_800D7A68;
extern E D_800D7A6C[];
extern u8 D_800D7DD0[];
extern u8 D_800D7E34[];
extern s32 D_800E1FA0;
extern s32 D_800E1FA4;
void *loading_get_sounds_folder(void);
s32 track_get_rally(void);
s32 track_get_stage(void);
s32 race_get_arcade_level(void);
s32 race_get_arcade_race(void);
s32 race_is_arcade(void);
s32 race_is_championship_finale(void);
void gfx_free_polygon_buffers(void);
void gfx_restore_polygon_buffers(void);
s32 cd_load_file(u8 *);
void sprintf(u8 *, u8 *, void *, s32);
void snd_install_bank(s32, s32);
void snd_reset_tyre_sounds(void);

void snd_load_surface_bank(void) {
    u8 n;
    s32 i;

    track_get_rally();
    track_get_stage();
    gfx_free_polygon_buffers();
    if (race_is_championship_finale() != 0) {
        n = 1;
    } else {
        if (race_is_arcade() != 0) {
            n = D_800D7E34[race_get_arcade_level() * 3 + race_get_arcade_race()];
        } else {
            n = D_800D7DD0[track_get_stage() + track_get_rally() * 11];
        }
    }
    sprintf(D_80054B6C, D_8005BB14, loading_get_sounds_folder(), n);
    D_800D7A68 = cd_load_file(D_80054B6C);
    snd_install_bank(D_800D7A68, 1);
    for (i = 0; i < 31; i++) {
        D_800D7A6C[i].u14 = i;
        D_800D7A6C[i].uC = i + (D_800D7A6C[i].c << 16);
        D_800D7A6C[i].u18 = D_800D7A6C[i].uC + (D_800D7A6C[i].a << 16);
        D_800D7A6C[i].u10 = D_800D7A6C[i].u18 + (D_800D7A6C[i].d << 16);
    }
    D_800E1FA0 = 0x1E;
    D_800E1FA4 = 0x1001E;
    gfx_restore_polygon_buffers();
    snd_reset_tyre_sounds();
}
