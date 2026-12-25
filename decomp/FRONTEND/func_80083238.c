/* menu_adjust_screen_position - Lets the player move the whole picture on the television with the direction buttons, within limits, and puts it back where it was if they cancel. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 p[0x4158]; s8 x, y; } G;
typedef struct { s32 u0, u4; } K;
extern G *D_80049A00;
extern u8 D_80098840;
extern u8 D_80098841;
void pad_update_all(void);
K *pad_get_state(s32);
void gfx_set_screen_offset_x(u8);
void gfx_set_screen_offset_y(u8);

s32 menu_adjust_screen_position(void) {
    s32 f;

    pad_update_all();
    f = pad_get_state(0)->u4;
    if ((f & 0x80) && D_80049A00->x >= -11) {
        D_80049A00->x--;
    } else if ((f & 0x20) && D_80049A00->x < 40) {
        D_80049A00->x++;
    }
    if ((f & 0x10) && D_80049A00->y > 0) {
        D_80049A00->y--;
    } else if ((f & 0x40) && D_80049A00->y < 40) {
        D_80049A00->y++;
    }
    if (f & 0x1000) {
        D_80049A00->x = D_80098840;
        D_80049A00->y = D_80098841;
    }
    gfx_set_screen_offset_x(D_80049A00->x);
    gfx_set_screen_offset_y(D_80049A00->y);
    return 0;
}
