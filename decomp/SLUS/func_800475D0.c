/* gfx_set_shine_picture - Chooses the picture used for the reflections on shiny things such as the car body. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 unk0; s16 unk2; s16 unk4; u16 unk6; s16 unk8; s16 unkA; u16 unkC; u8 unkE; } Obj;
extern s32 D_80019084;
extern s32 D_80019088;
void gfx_set_shine_picture(Obj *arg0) {
    s32 k = arg0->unkC & 0x3F;
    s32 n = arg0->unkE;
    D_80019084 = arg0->unk6 | (arg0->unk2 << 0x10);
    D_80019088 = (k << 2) | (n << 8);
}
