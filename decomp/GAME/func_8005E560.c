/* car_setup_model_parts - Finds the pieces of a car's 3D model (wheels, body parts, glass, lamps), sets their drawing order and transparency, and notes the textures used for clean, cracked and broken glass. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 b[4]; } C4;
extern void *D_800D8F50[];
extern void *D_800D8F70[];
void gfx_set_part_draw_order();
s32 gfx_get_part_draw_order();
void gfx_set_part_blend_mode();
void *gfx_find_node_by_part();
void gfx_set_part_fixed_brightness();
void gfx_clear_part_draw_flags();
void *car_get_model_info();
void car_init_light_palettes();

void car_setup_model_parts(s32 arg0, void *arg1, s32 arg2) {
    C4 sp10;
    C4 sp18;
    s32 var_a3;
    s32 temp_s1;
    C4 *uv;
    void **base;
    s8 temp_a1_3;
    void **temp_s3;
    void **temp_v1;
    void **temp_v1_2;
    void *temp_a1;
    void *temp_s0;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;

    temp_s1 = M2C_FIELD(car_get_model_info(), s32 *, 4);
    base = D_800D8F50;
    temp_s3 = (void **)(arg0 * 4 + (u32)base);
    temp_s0 = *temp_s3;
    M2C_FIELD(temp_s0, void **, 0) = (void *) M2C_FIELD(arg1, void **, 0x6E0);
    M2C_FIELD(temp_s0, void **, 4) = (void *) M2C_FIELD(arg1, void **, 0x6E4);
    M2C_FIELD(temp_s0, void **, 8) = (void *) M2C_FIELD(arg1, void **, 0x6E8);
    M2C_FIELD(temp_s0, void **, 0xC) = (void *) M2C_FIELD(arg1, void **, 0x6EC);
    M2C_FIELD(temp_s0, void **, 0x10) = gfx_find_node_by_part(temp_s1, 9);
    M2C_FIELD(temp_s0, void **, 0x14) = gfx_find_node_by_part(temp_s1, 5);
    M2C_FIELD(temp_s0, void **, 0x18) = gfx_find_node_by_part(temp_s1, 8);
    M2C_FIELD(temp_s0, void **, 0x1C) = gfx_find_node_by_part(temp_s1, 6);
    M2C_FIELD(temp_s0, void **, 0x20) = gfx_find_node_by_part(temp_s1, 0xD);
    M2C_FIELD(temp_s0, void **, 0x24) = gfx_find_node_by_part(temp_s1, 7);
    M2C_FIELD(temp_s0, void **, 0x28) = gfx_find_node_by_part(temp_s1, 0xA);
    M2C_FIELD(temp_s0, void **, 0x2C) = gfx_find_node_by_part(temp_s1, 0xB);
    M2C_FIELD(temp_s0, void **, 0x30) = gfx_find_node_by_part(temp_s1, 0xE);
    if (M2C_FIELD(temp_s0, void **, 0x2C) == NULL) {
        M2C_FIELD(temp_s0, void **, 0x2C) = gfx_find_node_by_part(temp_s1, 0xC);
    }
    M2C_FIELD(temp_s0, s8 *, 0x34) = gfx_get_part_draw_order(M2C_FIELD(temp_s0, void **, 0));
    M2C_FIELD(temp_s0, s8 *, 0x35) = gfx_get_part_draw_order(M2C_FIELD(temp_s0, void **, 4));
    M2C_FIELD(temp_s0, s8 *, 0x36) = gfx_get_part_draw_order(M2C_FIELD(temp_s0, void **, 8));
    M2C_FIELD(temp_s0, s8 *, 0x37) = gfx_get_part_draw_order(M2C_FIELD(temp_s0, void **, 0xC));
    M2C_FIELD(temp_s0, s8 *, 0x38) = gfx_get_part_draw_order(M2C_FIELD(temp_s0, void **, 0x10));
    M2C_FIELD(temp_s0, s8 *, 0x39) = gfx_get_part_draw_order(M2C_FIELD(temp_s0, void **, 0x14));
    M2C_FIELD(temp_s0, s8 *, 0x3A) = gfx_get_part_draw_order(M2C_FIELD(temp_s0, void **, 0x18));
    M2C_FIELD(temp_s0, s8 *, 0x3B) = gfx_get_part_draw_order(M2C_FIELD(temp_s0, void **, 0x1C));
    M2C_FIELD(temp_s0, s8 *, 0x3C) = gfx_get_part_draw_order(M2C_FIELD(temp_s0, void **, 0x20));
    M2C_FIELD(temp_s0, s8 *, 0x3D) = gfx_get_part_draw_order(M2C_FIELD(temp_s0, void **, 0x24));
    M2C_FIELD(temp_s0, s8 *, 0x3E) = gfx_get_part_draw_order(M2C_FIELD(temp_s0, void **, 0x28));
    M2C_FIELD(temp_s0, s8 *, 0x3F) = gfx_get_part_draw_order(M2C_FIELD(temp_s0, void **, 0x2C));
    M2C_FIELD(temp_s0, s8 *, 0x40) = gfx_get_part_draw_order(M2C_FIELD(temp_s0, void **, 0x30));
    gfx_set_part_draw_order(M2C_FIELD(temp_s0, void **, 0), M2C_FIELD(temp_s0, s8 *, 0x34) + 1);
    gfx_set_part_draw_order(M2C_FIELD(temp_s0, void **, 4), M2C_FIELD(temp_s0, s8 *, 0x35) + 1);
    gfx_set_part_draw_order(M2C_FIELD(temp_s0, void **, 8), M2C_FIELD(temp_s0, s8 *, 0x36) + 1);
    gfx_set_part_draw_order(M2C_FIELD(temp_s0, void **, 0xC), M2C_FIELD(temp_s0, s8 *, 0x37) + 1);
    gfx_set_part_draw_order(M2C_FIELD(temp_s0, void **, 0x10), M2C_FIELD(temp_s0, s8 *, 0x38));
    gfx_set_part_draw_order(M2C_FIELD(temp_s0, void **, 0x14), M2C_FIELD(temp_s0, s8 *, 0x39) + 1);
    gfx_set_part_draw_order(M2C_FIELD(temp_s0, void **, 0x18), M2C_FIELD(temp_s0, s8 *, 0x3A) - 1);
    gfx_set_part_draw_order(M2C_FIELD(temp_s0, void **, 0x1C), M2C_FIELD(temp_s0, s8 *, 0x3B) + 2);
    gfx_set_part_draw_order(M2C_FIELD(temp_s0, void **, 0x20), M2C_FIELD(temp_s0, s8 *, 0x3C) - 3);
    gfx_set_part_draw_order(M2C_FIELD(temp_s0, void **, 0x24), M2C_FIELD(temp_s0, s8 *, 0x3D));
    gfx_set_part_draw_order(M2C_FIELD(temp_s0, void **, 0x28), M2C_FIELD(temp_s0, s8 *, 0x3E));
    gfx_set_part_draw_order(M2C_FIELD(temp_s0, void **, 0x2C), M2C_FIELD(temp_s0, s8 *, 0x3F));
    gfx_set_part_draw_order(M2C_FIELD(temp_s0, void **, 0x30), M2C_FIELD(temp_s0, s8 *, 0x40) - 1);
    gfx_set_part_fixed_brightness(M2C_FIELD(temp_s0, void **, 0x30), 0xFF);
    gfx_set_part_blend_mode(M2C_FIELD(temp_s0, void **, 0x30), 1);
    gfx_set_part_fixed_brightness(M2C_FIELD(temp_s0, void **, 0x1C), 0x80);
    gfx_clear_part_draw_flags(M2C_FIELD(temp_s0, void **, 0x10), 1);
    gfx_clear_part_draw_flags(M2C_FIELD(temp_s0, void **, 0x2C), 1);
    temp_v0 = M2C_FIELD(temp_s0, void **, 0);
    if (temp_v0 != NULL) {
        temp_a1 = M2C_FIELD(temp_v0, void **, 0x10);
        temp_v1 = &D_800D8F70[arg0];
        M2C_FIELD(*temp_v1, u16 *, 0) = (u16) M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 6);
        M2C_FIELD(*temp_v1, u16 *, 2) = (u16) M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0x16);
        M2C_FIELD(*temp_v1, u16 *, 4) = (u16) M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0x1A);
        M2C_FIELD(*temp_v1, u16 *, 6) = (u16) M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0xA);
        M2C_FIELD(*temp_v1, u16 *, 8) = (u16) M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 2);
        M2C_FIELD(*temp_v1, u16 *, 0xA) = (u16) M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0xE);
        M2C_FIELD(*temp_v1, u16 *, 0xC) = (u16) M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0x12);
        sp10 = M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), C4 *, 4);
        sp18 = M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), C4 *, 0);
        temp_a1 = M2C_FIELD(M2C_FIELD(temp_s0, void **, 0), void **, 0x10);
        uv = (C4 *)((u8 *)temp_s0 + 0x44);
        uv[1] = sp10;
        uv[5] = sp10;
        uv[6] = sp10;
        uv[2] = sp10;
        uv[0] = sp18;
        uv[3] = sp18;
        uv[4] = sp18;
        M2C_FIELD(temp_a1, C4 **, 4) = uv;
        temp_a1 = M2C_FIELD(M2C_FIELD(temp_s0, void **, 4), void **, 0x10);
        uv = (C4 *)((u8 *)temp_s0 + 0x60);
        uv[1] = sp10;
        uv[5] = sp10;
        uv[6] = sp10;
        uv[2] = sp10;
        uv[0] = sp18;
        uv[3] = sp18;
        uv[4] = sp18;
        M2C_FIELD(temp_a1, C4 **, 4) = uv;
        temp_a1 = M2C_FIELD(M2C_FIELD(temp_s0, void **, 8), void **, 0x10);
        uv = (C4 *)((u8 *)temp_s0 + 0x7C);
        uv[1] = sp10;
        uv[5] = sp10;
        uv[6] = sp10;
        uv[2] = sp10;
        uv[0] = sp18;
        uv[3] = sp18;
        uv[4] = sp18;
        M2C_FIELD(temp_a1, C4 **, 4) = uv;
        temp_a1 = M2C_FIELD(M2C_FIELD(temp_s0, void **, 0xC), void **, 0x10);
        uv = (C4 *)((u8 *)temp_s0 + 0x98);
        uv[1] = sp10;
        uv[5] = sp10;
        uv[6] = sp10;
        uv[2] = sp10;
        uv[0] = sp18;
        uv[3] = sp18;
        uv[4] = sp18;
        M2C_FIELD(temp_a1, C4 **, 4) = uv;
    }
    temp_v0_2 = M2C_FIELD(temp_s0, void **, 0x24);
    if (temp_v0_2 != NULL) {
        temp_a1 = M2C_FIELD(temp_v0_2, void **, 0x10);
        if (arg2 & 0xFF) {
            temp_v1_2 = &D_800D8F70[arg0];
            M2C_FIELD(*temp_v1_2, u16 *, 0xE) = (u16) M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0x26);
            M2C_FIELD(*temp_v1_2, u16 *, 0x10) = (u16) M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0x2A);
            M2C_FIELD(*temp_v1_2, u16 *, 0x12) = (u16) M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0x2E);
            M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0x32) = (u16) M2C_FIELD(*temp_v1_2, u16 *, 0xE);
            M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0x2A) = (u16) M2C_FIELD(*temp_v1_2, u16 *, 0xE);
            M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0x2E) = (u16) M2C_FIELD(*temp_v1_2, u16 *, 0xE);
            M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0x26) = (u16) M2C_FIELD(*temp_v1_2, u16 *, 0xE);
            M2C_FIELD(*temp_v1_2, u16 *, 0x14) = (u16) M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0x36);
            M2C_FIELD(*temp_v1_2, u16 *, 0x16) = (u16) M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0x3A);
            M2C_FIELD(*temp_v1_2, u16 *, 0x18) = (u16) M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0x46);
            M2C_FIELD(*temp_v1_2, u16 *, 0x1A) = (u16) M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0x4A);
            M2C_FIELD(*temp_v1_2, u16 *, 0x14) = (u16) M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0x36);
            M2C_FIELD(*temp_v1_2, u16 *, 0x16) = (u16) M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0x3A);
            M2C_FIELD(*temp_v1_2, u16 *, 0x18) = (u16) M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0x46);
            M2C_FIELD(*temp_v1_2, u16 *, 0x1A) = (u16) M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0x4A);
            M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0x36) = (u16) M2C_FIELD(*temp_v1_2, u16 *, 0x14);
            M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0x3A) = (u16) M2C_FIELD(*temp_v1_2, u16 *, 0x14);
            M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0x3E) = (u16) M2C_FIELD(*temp_v1_2, u16 *, 0x14);
            M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0x42) = (u16) M2C_FIELD(*temp_v1_2, u16 *, 0x14);
            M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0x46) = (u16) M2C_FIELD(*temp_v1_2, u16 *, 0x18);
            M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0x4A) = (u16) M2C_FIELD(*temp_v1_2, u16 *, 0x18);
            M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0x4E) = (u16) M2C_FIELD(*temp_v1_2, u16 *, 0x18);
            M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), u16 *, 0x52) = (u16) M2C_FIELD(*temp_v1_2, u16 *, 0x18);
            M2C_FIELD(*temp_s3, s8 *, 0x41) = 1;
        } else {
            M2C_FIELD(*temp_s3, s8 *, 0x41) = 0;
        }
    }
    if (M2C_FIELD(temp_s0, void **, 0x30) != NULL) {
        temp_a1_3 = M2C_FIELD(arg1, s8 *, 0xABB);
        var_a3 = 0;
        if ((temp_a1_3 < 6) || (temp_a1_3 == 8) || (temp_a1_3 == 9) || (temp_a1_3 == 0xB) || (temp_a1_3 == 0xC)) {
            var_a3 = 1;
        }
        temp_a1 = M2C_FIELD(M2C_FIELD(temp_s0, void **, 0x30), void **, 0x10);
        temp_v0_3 = M2C_FIELD(temp_a1, void **, 4);
        car_init_light_palettes(arg0, M2C_FIELD(temp_v0_3, u16 *, 0x1E), M2C_FIELD(temp_v0_3, u16 *, 0x22), var_a3);
    }
}
