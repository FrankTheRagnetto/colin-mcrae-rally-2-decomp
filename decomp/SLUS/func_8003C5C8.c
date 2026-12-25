/* gfx_set_scene_ambient_color - Sets the colour of the general light that falls on everything in the 3D scene, multiplied by the general light's strength. */
typedef int s32; typedef unsigned char u8;
typedef struct { u8 c[4]; } Col;
extern Col D_8004B320;
extern s32 D_8004B324;
void gfx_set_ambient_light(Col *);

void gfx_set_scene_ambient_color(Col *arg0) {
    Col out;

    D_8004B320 = *arg0;
    out.c[0] = (D_8004B324 * arg0->c[0]) >> 16;
    out.c[1] = (D_8004B324 * arg0->c[1]) >> 16;
    out.c[2] = (D_8004B324 * arg0->c[2]) >> 16;
    gfx_set_ambient_light(&out);
}
