/* cam_set_default_custom_view - Saves the player's adjustable camera, with its height, distance, tilt and follow time, as the starting choice for new players. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { u8 pad0[0x28]; s32 unk28; s32 unk2C; s32 unk30; s16 unk34; } Glob;
typedef struct { s32 unk0; s32 unk4; s32 unk8; } Src;
extern Glob D_8004C64C;

void cam_set_default_custom_view(Src *arg0, s16 arg1, s32 arg2) {
    D_8004C64C.unk28 = arg0->unk4;
    D_8004C64C.unk2C = arg0->unk8;
    D_8004C64C.unk34 = arg1;
    D_8004C64C.unk30 = arg2;
}
