/* menu_draw_setup_screen - Draws one picture of the set-up screens: the current menu, the 3D scene with the car, then puts it on the television. */
typedef unsigned char u8; typedef int s32;
extern u8 D_80056BB0[];
extern s32 D_80075D84;
extern s32 D_80075D88;
void gfx_stub_scene_setup_numbers(s32, s32, s32, s32);
void menu_service_draw(void);
void gfx_stub_before_view_draw(s32, s32, void *, s32);
void gfx_draw_scene(s32, s32, void *, s32);
void gfx_present_frame(void);

void menu_draw_setup_screen(void) {
    u8 *p = D_80056BB0;

    gfx_stub_scene_setup_numbers(0x2AAC0, 0x4326E, 0xFA0000, 0x10000);
    menu_service_draw();
    gfx_stub_before_view_draw(D_80075D88, D_80075D84, p, 0);
    gfx_draw_scene(D_80075D88, D_80075D84, p, 0);
    gfx_present_frame();
}
