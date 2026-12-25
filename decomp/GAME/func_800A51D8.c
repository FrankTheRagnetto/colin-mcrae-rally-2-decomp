/* gfx_load_particle_textures - Loads the pictures for smoke, dust, snow, splashes and other small flying effects, and sets how see-through each one is. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern s32 D_800DEB78, D_800DEB7C, D_800DEB80, D_800DEB84, D_800DEB88, D_800DEB94, D_800DEB90, D_800DEB98, D_800DEBA0, D_800DEB8C;
extern s32 D_800DEBF0, D_800DED50;
extern s32 D_800DEBB0[], D_800DEBC8[], D_800DEBD0[], D_800DEBE0[], D_800DEC00[], D_800DEC20[];
void gfx_set_picture_blend(s32, s32);
s32 gfx_load_picture(s32 *, s32);
s32 *cd_take_next_pack_item(void);
void gfx_set_impact_particle_textures(s32, s32);

void gfx_load_particle_textures(void) {
    s32 i;

    D_800DEB78 = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800DEB7C = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800DEB80 = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800DEB84 = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800DEB88 = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800DEB94 = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800DEB90 = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800DEB98 = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800DEBA0 = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800DED50 = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800DEBF0 = gfx_load_picture(cd_take_next_pack_item(), 0);
    gfx_set_picture_blend(D_800DEB78, 1);
    gfx_set_picture_blend(D_800DEB7C, 0xFF);
    gfx_set_picture_blend(D_800DEB80, 0);
    gfx_set_picture_blend(D_800DEB84, 1);
    gfx_set_picture_blend(D_800DEB88, 2);
    gfx_set_picture_blend(D_800DEB94, 1);
    gfx_set_picture_blend(D_800DEB90, 1);
    gfx_set_picture_blend(D_800DEB98, 1);
    gfx_set_picture_blend(D_800DEBA0, 1);
    gfx_set_picture_blend(D_800DEBF0, 0xFF);
    for (i = 0; i < 4; i++) {
        D_800DEBE0[i] = gfx_load_picture(cd_take_next_pack_item(), 0);
        gfx_set_picture_blend(D_800DEBE0[i], 0xFF);
    }
    for (i = 0; i < 5; i++) {
        D_800DEBB0[i] = gfx_load_picture(cd_take_next_pack_item(), 0);
        gfx_set_picture_blend(D_800DEBB0[i], 0xFF);
    }
    for (i = 0; i < 2; i++) {
        D_800DEBC8[i] = gfx_load_picture(cd_take_next_pack_item(), 0);
        gfx_set_picture_blend(D_800DEBC8[i], 0xFF);
    }
    for (i = 0; i < 2; i++) {
        D_800DEBD0[i] = gfx_load_picture(cd_take_next_pack_item(), 0);
        gfx_set_picture_blend(D_800DEBC8[i], 0xFF);
    }
    for (i = 0; i < 8; i++) {
        D_800DEC00[i] = gfx_load_picture(cd_take_next_pack_item(), 0);
        gfx_set_picture_blend(D_800DEC00[i], 0);
    }
    for (i = 0; i < 4; i++) {
        D_800DEC20[i] = gfx_load_picture(cd_take_next_pack_item(), 0);
        gfx_set_picture_blend(D_800DEC20[i], 1);
    }
    D_800DEB8C = D_800DEB88;
    gfx_set_impact_particle_textures(D_800DEB78, D_800DEB7C);
}
