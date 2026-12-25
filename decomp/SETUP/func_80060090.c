/* trk_get_surface_mix - Gives the list of road surfaces of a stage, each with its percentage, and says how many there are. */
typedef int s32; typedef unsigned char u8;
typedef struct { u8 unk0; u8 unk1; u8 n; u8 unk3; u8 data[0x20]; } E;
extern E D_80074EFC[][11];

u8 trk_get_surface_mix(u8 **arg0, s32 arg1, s32 arg2) {
    *arg0 = D_80074EFC[arg1][arg2].data;
    return D_80074EFC[arg1][arg2].n;
}
