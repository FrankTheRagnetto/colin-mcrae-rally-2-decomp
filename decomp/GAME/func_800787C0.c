/* cam_get_custom_offset - Tells the height and distance a player chose for the adjustable chase camera. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 a, b, c; } V;
extern V D_800DA6D8[];
void cam_get_custom_offset(V *arg0, u8 arg1) {
    *arg0 = D_800DA6D8[arg1];
}
