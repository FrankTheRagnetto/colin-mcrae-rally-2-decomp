/* gfx_set_night_sky - Gives the sky one fixed look with nearly every colour black, used instead of the changing weather colours on stages that start at nine in the evening or later. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 v[4]; } Col;
extern Col D_8005AE1C;
void sys_fill_memory(void *, s32, s32);
void gfx_set_cloud_layer_color(void *, void *);
void gfx_set_horizon_color(void *, void *);
void gfx_set_sky_overlay_color(void *);

void gfx_set_night_sky(void) {
    Col a, b, c, d, e, f, g, h;

    sys_fill_memory(&a, 0, 4);
    sys_fill_memory(&b, 0, 4);
    c = D_8005AE1C;
    sys_fill_memory(&d, 0, 4);
    sys_fill_memory(&e, 0, 4);
    sys_fill_memory(&f, 0, 4);
    sys_fill_memory(&g, 0, 4);
    sys_fill_memory(&h, 0, 4);
    gfx_set_cloud_layer_color(&a, &b);
    gfx_color_sky_dome(&c, &d, &e, 0);
    gfx_set_horizon_color(&f, &g);
    gfx_set_sky_overlay_color(&h);
    gfx_set_sky_heights(0xFFFD8000, 0xFFFD8000, 0xFFFD8000);
}
