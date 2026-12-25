/* cam_get_default_custom_view - Hands out the standard settings of the adjustable camera: height, distance, tilt and how quickly it follows the car. */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
typedef struct { u8 pad0[0x28]; s32 unk28; s32 unk2C; s32 unk30; u16 unk34; } Glob;
typedef struct { s32 unk0; s32 unk4; s32 unk8; } Src;
extern Glob D_8004C64C;

void cam_get_default_custom_view(Src *arg0, u16 *arg1, s32 *arg2) {
    s32 a;
    u16 b;

    arg0->unk0 = 0;
    arg0->unk4 = D_8004C64C.unk28;
    a = D_8004C64C.unk2C;
    b = D_8004C64C.unk34;
    arg0->unk8 = a;
    *arg1 = b;
    *arg2 = D_8004C64C.unk30;
}
