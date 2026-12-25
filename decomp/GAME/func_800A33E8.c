/* gfx_load_lamp_textures - Switches off all lamps left from before and loads the pictures for the glow of car lamps and for its reflection on the road. */
typedef int s32;
typedef struct { s32 a[4]; } Q;
extern Q D_800DEA9C;
extern Q D_800DEAAC;
extern void gfx_clear_glows(void);
extern void sys_register_cleanup();
extern s32 gfx_load_picture(s32 *, s32);
extern s32 *cd_take_next_pack_item(void);

void gfx_load_lamp_textures(void) {
    gfx_clear_glows();
    sys_register_cleanup(gfx_clear_glows, 0);
    D_800DEA9C.a[2] = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800DEA9C.a[1] = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800DEA9C.a[0] = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800DEAAC.a[2] = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800DEAAC.a[1] = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800DEAAC.a[0] = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800DEA9C.a[3] = D_800DEA9C.a[2];
    D_800DEAAC.a[3] = D_800DEAAC.a[2];
}
