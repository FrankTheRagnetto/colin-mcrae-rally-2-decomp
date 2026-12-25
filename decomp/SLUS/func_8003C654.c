/* gfx_get_scene_ambient_color - Tells the colour chosen for the general light of the 3D scene, before its strength is applied. */
typedef unsigned char u8;
typedef struct { u8 r, g, b, a; } Color;
extern Color D_8004B320;

void gfx_get_scene_ambient_color(Color *out) {
    *out = D_8004B320;
}
