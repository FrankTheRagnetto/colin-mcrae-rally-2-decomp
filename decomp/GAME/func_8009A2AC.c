/* gfx_is_fading - Tells whether a player's screen is fading in or out at the moment. */
typedef unsigned char u8; typedef int s32;
extern s32 D_800DB7A8[];
s32 gfx_is_fading(u8 arg0) {
    return D_800DB7A8[arg0] != 0;
}
