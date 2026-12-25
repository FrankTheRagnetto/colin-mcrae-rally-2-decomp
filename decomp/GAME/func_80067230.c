/* gfx_create_sun_light - Creates the main light of the race scene, a sun shining from a fixed direction, and sets the starting brightness: 60% from the sun and 40% everywhere. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s16 x, y, z, w; } SV;
typedef struct { s32 x, y, z; } V;
extern SV D_8005AF54;
extern V D_8005AF5C;
extern s32 D_800D6BA0;
s32 math_vector_length(V *);
void math_divide_vector(V *, V *, s32);
void gfx_set_colour_strength(s32);
s32 gfx_create_light(s32, s32, s32, s32, V *, SV *, s32);
void gfx_set_scene_ambient_color(u8 *);
void gfx_set_sun_share(s32);
void gfx_set_ambient_level(s32);
void gfx_set_shine_strength(s32);
s32 gfx_get_scene_root(void);
void gfx_store_light_ground_direction(V *);

s32 gfx_create_sun_light(void) {
    SV sv = D_8005AF54;
    u8 col[4];
    V v = D_8005AF5C;
    V out;
    s32 r;

    r = gfx_create_light(0, 0x9999, 0x9999, 0x9999, &v, &sv, gfx_get_scene_root());
    D_800D6BA0 = r;
    math_divide_vector(&out, &v, math_vector_length(&v));
    gfx_store_light_ground_direction(&out);
    v.y = v.y / 2;
    gfx_set_ambient_level(0x6666);
    gfx_set_sun_share(0x9999);
    col[0] = 0xFF;
    col[1] = 0xFF;
    col[2] = 0xFF;
    col[3] = 0xFF;
    gfx_set_scene_ambient_color(col);
    gfx_set_shine_strength(0x96);
    gfx_set_colour_strength(0xFF);
    return r;
}
