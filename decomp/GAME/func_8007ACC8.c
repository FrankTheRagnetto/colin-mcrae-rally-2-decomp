/* cam_init_all - Sets up all the race cameras: two slots for each of two players, the on-car spots, the car's interior, and a shorter drawing distance if the stage starts or ends at nine in the evening or later. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { s16 x, y, z; } SVec;
typedef struct { u8 unk0, unk1, unk2, unk3; s32 unk4; u8 pad8[0x48]; s32 unk50; } Cam;
extern u8 D_800DAA40[];
extern Cam D_800DAA54[];
extern s32 D_800DAC4C[];
extern s32 D_800DACB4[];
extern s32 D_800DACBC[];
extern s32 D_800DACCC[];
extern u8 D_800DACD4[];
extern u8 D_800DACE0[];
extern Cam D_800DACE4[];
extern void *D_800DAD94[];
u16 track_get_start_time_of_day(void);
u16 trk_get_end_time_of_day(void);
void *gfx_create_camera();
void sys_register_cleanup();
s32 gfx_get_scene_root(void);
void cam_load_on_car_spots(void);
void cam_reset_custom_view(u8);
void cam_init_cockpit(void);
void cam_create_cockpit(u8, u8);
void cam_free_all();

void cam_init_all(void) {
    SVec rot;
    Vec pos;
    u8 wide = 0;
    u8 i;

    if (track_get_start_time_of_day() >= 0x834 || trk_get_end_time_of_day() >= 0x834) {
        wide = 1;
    }
    sys_register_cleanup(cam_free_all, 0);
    cam_init_cockpit();
    cam_load_on_car_spots();
    for (i = 0; i < 4; i++) {
        D_800DAA54[i].unk0 = i;
        D_800DAA54[i].unk2 = i / 2; D_800DAA54[i].unk1 = D_800DAA54[i].unk2;
        D_800DAA54[i].unk50 = 0;
        cam_create_cockpit(i, D_800DAA54[i].unk2);
    }
    pos.x = 0;
    pos.y = 0;
    pos.z = 0;
    rot.x = 0;
    rot.y = 0;
    rot.z = 0;
    for (i = 0; i < 2; i++) {
        D_800DAD94[i] = gfx_create_camera(&pos, &rot, 0, gfx_get_scene_root());
        D_800DACE4[i].unk4 = 0;
        D_800DACCC[i] = 0xFFFF0000;
        D_800DACD4[i] = 0;
        D_800DAA40[i] = 0;
        D_800DACE0[i] = 0;
        D_800DACBC[i] = 0;
        if (wide) {
            D_800DACB4[i] = 0x500000;
        } else {
            D_800DACB4[i] = 0x960000;
        }
        D_800DAC4C[i] = 0;
        cam_reset_custom_view(i);
    }
}
