/* gfx_get_road_reflection_strength - Tells how strongly a car's lamps shine back from the road, depending on the surface under the wheel and blending towards its wet version. */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
extern u16 D_800D8914[];
extern u8 D_800D8974[];
s32 math_mul_fixed();

s32 gfx_get_road_reflection_strength(s32 arg0) {
    s32 next = D_800D8974[arg0];
    s32 a = D_800D8914[arg0];

    return a + math_mul_fixed(D_800D8914[next] - a);
}
