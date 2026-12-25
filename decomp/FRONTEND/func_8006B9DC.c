/* menu_draw_profile_info_box - Draws the framed box at the top of the memory card screen: a heading, the details of the profile under the cursor, and a hint line in the corner. */
typedef unsigned char u8; typedef unsigned short u16; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s16 x, y, w, h; } Rect;
extern Rect *D_80049A00;
extern Col D_80091974;
extern Col D_80091978;
extern Rect D_8009AA90;
extern u8 D_8009AB08[];
extern u8 D_8009AB8C[];
extern u8 D_8009AE00[];
void menu_draw_box_outline(Rect *, Col *);
void text_draw_string(s32, u8 *, s16, s16, Col *, s32);
u8 *text_get_string(s32);
#define W (D_80049A00->w)
#define H (D_80049A00->h)

void menu_draw_profile_info_box(void) {
    D_8009AA90.x = W * 60 / 640;
    D_8009AA90.y = H * 76 / 480;
    D_8009AA90.w = W - W * 60 / 640 * 2;
    D_8009AA90.h = H * 100 / 480;
    menu_draw_box_outline(&D_8009AA90, &D_80091978);
    text_draw_string(0, text_get_string(0xCD), W * 60 / 640 + 2, H * 76 / 480 + 1, &D_80091978, 9);
    text_draw_string(1, D_8009AE00, W * 220 / 640 - W * 10 / 640, H * 76 / 480 + H * 35 / 480, &D_80091978, 0x14);
    text_draw_string(1, D_8009AB08, W * 220 / 640, H * 76 / 480 + H * 35 / 480, &D_80091974, 0x11);
    text_draw_string(1, D_8009AB8C, W - W * 60 / 640 - 6, H * 76 / 480 + H * 100 / 480 - 4, &D_80091974, 0x24);
}
