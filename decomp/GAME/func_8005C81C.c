/* gfx_load_sky - Loads the stage's sky from disc: six sky models and their pictures, with one pair of pictures chosen by the stage's weather, then prepares the dome. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s32 t[8]; } Tab;
typedef struct { u32 a, b; } Info;
typedef struct { s32 a[4]; s32 tex; } Res;
extern u8 D_80054B6C[];
extern Tab D_8005ADD8;
extern u8 D_8005ADF8[];
extern u8 D_8005AE04[];
extern u8 *D_800D6A7C;
extern u8 D_800D6A80;
extern s32 D_800D6A84;
extern s32 D_800D6A88;
extern s32 D_800D6A8C;
extern s32 D_800D6A90;
extern s32 D_800D6A94;
extern s32 D_800D6A98;
extern u8 *D_800D6AF0[];
extern u8 D_800D8F08[];
extern u8 D_800D8F0C;
u8 *loading_get_tracks_folder(void);
Info *track_get_stage_weather(u8);
u8 track_get_stage(void);
u8 race_get_arcade_level(void);
u8 race_get_arcade_race(void);
u8 race_is_arcade(void);
void gfx_free_polygon_buffers(void);
void gfx_restore_polygon_buffers(void);
void sprintf();
void sys_resize_memory(u8 *, s32);
void func_80028448(s32);
Res *trk_take_first_scenery_object(void);
void gfx_prepare_model_file(u8 *, s32, s32);
void sys_register_cleanup();
void rand(void);
void *gfx_load_picture(u8 *, s32);
u8 *cd_take_next_pack_item(void);
u8 *cd_open_pack(u8 *);
void gfx_set_shine_picture(void *);
void gfx_measure_sky_dome(s32);
void gfx_free_sky(void);
u8 *trk_get_stage_folder(void);

void gfx_load_sky(void) {
    u8 *m;
    u8 *e;
    Info *n;
    s32 k;

    gfx_free_polygon_buffers();
    D_800D8F08[0] = 0;
    D_800D8F08[1] = 0;
    D_800D8F08[2] = 0;
    D_800D8F0C = 0;
    if (D_800D6A80 == 0) {
        sys_register_cleanup(gfx_free_sky, 0);
        D_800D6A80 = 1;
    }
    if (race_is_arcade()) {
        s32 i = race_get_arcade_level() * 3 + race_get_arcade_race();
        Tab t = D_8005ADD8;
        sprintf(D_80054B6C, D_8005ADF8, loading_get_tracks_folder(), D_800D6AF0[t.t[i]]);
    } else {
        sprintf(D_80054B6C, D_8005AE04, trk_get_stage_folder());
    }
    m = D_800D6A7C = cd_open_pack(D_80054B6C);
    if (m) {
        gfx_prepare_model_file(cd_take_next_pack_item(), 0, 0);
        D_800D6A84 = trk_take_first_scenery_object()->tex;
        gfx_prepare_model_file(cd_take_next_pack_item(), 0, 0);
        D_800D6A88 = trk_take_first_scenery_object()->tex;
        gfx_prepare_model_file(cd_take_next_pack_item(), 0, 0);
        D_800D6A8C = trk_take_first_scenery_object()->tex;
        gfx_prepare_model_file(cd_take_next_pack_item(), 0, 0);
        D_800D6A90 = trk_take_first_scenery_object()->tex;
        gfx_prepare_model_file(cd_take_next_pack_item(), 0, 0);
        D_800D6A94 = trk_take_first_scenery_object()->tex;
        gfx_prepare_model_file(cd_take_next_pack_item(), 0, 0);
        D_800D6A98 = trk_take_first_scenery_object()->tex;
        e = cd_take_next_pack_item();
        gfx_load_picture(e, 0x400);
        gfx_load_picture(cd_take_next_pack_item(), 0x400);
        gfx_load_picture(cd_take_next_pack_item(), 0x400);
        gfx_load_picture(cd_take_next_pack_item(), 0x400);
        gfx_load_picture(cd_take_next_pack_item(), 0x400);
        gfx_load_picture(cd_take_next_pack_item(), 0x400);
        gfx_load_picture(cd_take_next_pack_item(), 0x400);
        n = track_get_stage_weather(track_get_stage());
        if (n->a >= 2 || n->b >= 2) {
            k = 2;
        } else {
            rand();
            k = 0;
        }
        if (k == 0) {
            gfx_load_picture(cd_take_next_pack_item(), 0x400);
            gfx_load_picture(cd_take_next_pack_item(), 0x400);
            cd_take_next_pack_item();
            cd_take_next_pack_item();
            cd_take_next_pack_item();
            cd_take_next_pack_item();
        } else if (k == 1) {
            cd_take_next_pack_item();
            cd_take_next_pack_item();
            gfx_load_picture(cd_take_next_pack_item(), 0x400);
            gfx_load_picture(cd_take_next_pack_item(), 0x400);
            cd_take_next_pack_item();
            cd_take_next_pack_item();
        } else {
            cd_take_next_pack_item();
            cd_take_next_pack_item();
            cd_take_next_pack_item();
            cd_take_next_pack_item();
            gfx_load_picture(cd_take_next_pack_item(), 0x400);
            gfx_load_picture(cd_take_next_pack_item(), 0x400);
        }
        gfx_set_shine_picture(gfx_load_picture(cd_take_next_pack_item(), 0));
        func_80028448(0);
        sys_resize_memory(m, e - m);
        gfx_measure_sky_dome(D_800D6A84);
    }
    gfx_restore_polygon_buffers();
}
