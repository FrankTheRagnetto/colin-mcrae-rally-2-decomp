/* gfx_measure_frame_time - Measures how long the last picture took, as a fraction of one screen refresh, by counting the screen lines passed since the previous picture was shown. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u16 D_80050820;
s32 GetRCnt(u32);
u32 gfx_measure_frame_time(void) {
    return (((u32)((GetRCnt(0xF2000001) - D_80050820) & 0xFFFF) << 0xC) / 262) * 0x10;
}
