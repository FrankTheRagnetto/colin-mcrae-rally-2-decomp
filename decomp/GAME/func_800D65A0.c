/* gfx_set_rain_amount - Sets how heavily it rains or snows in one player's view and works out how many drops or flakes that means. (a best reading, not sure) */
typedef int s32; typedef short s16; typedef unsigned char u8;
typedef struct { u8 pad[0x54]; s32 unk54; s32 unk58; s32 unk5C; u8 pad60[0x14]; s16 unk74; u8 pad76[6]; } T;
extern s32 D_800E3D38;
extern T *D_800E422C;
s32 math_mul_fixed(s32, s32);

void gfx_set_rain_amount(s32 arg0, s32 arg1) {
    T *e = &D_800E422C[arg1];

    e->unk54 = arg0;
    e->unk5C = math_mul_fixed(math_mul_fixed(D_800E3D38, arg0), e->unk74 << 16);
}
