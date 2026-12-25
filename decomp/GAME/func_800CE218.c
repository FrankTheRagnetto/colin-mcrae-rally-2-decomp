/* trk_build_stage_paths - Puts together the folder and file name of the stage about to be raced, from the rally and stage number, or from the level and race number in arcade. */
typedef unsigned char u8; typedef signed char s8; typedef int s32; typedef unsigned int u32;
extern u8 D_8005BD80[];
extern u8 D_8005BD84[];
extern u8 D_8005BD90[];
extern u8 D_8005BDA0[];
extern u8 D_8005BDA8[];
extern s32 D_800D8CA0[];
extern s32 D_800D8CC4[];
extern u8 D_800E2C90[];
extern u8 D_800E2CD0[];
void *loading_get_tracks_folder(void);
u8 race_get_game_mode(void);
u8 track_get_rally(void);
u8 track_get_stage(void);
u8 race_get_arcade_level(void);
u8 race_get_arcade_race(void);
int sprintf();

void trk_build_stage_paths(void) {
    u8 buf[8];
    s32 n;

    sprintf(buf, D_8005BD80);
    if (race_get_game_mode() == 5 || race_get_game_mode() == 6 || race_get_game_mode() == 7) {
        n = race_get_arcade_level() * 3 + race_get_arcade_race();
        sprintf(D_800E2C90, D_8005BD84, loading_get_tracks_folder());
        sprintf(D_800E2CD0, D_8005BD90, D_800E2C90, n + 1, buf);
    } else {
        sprintf(D_800E2C90, D_8005BDA0, loading_get_tracks_folder(), D_800D8CA0[track_get_rally()]);
        sprintf(D_800E2CD0, D_8005BDA8, D_800E2C90, D_800D8CC4[track_get_rally()], track_get_stage() + 1, buf);
    }
}
