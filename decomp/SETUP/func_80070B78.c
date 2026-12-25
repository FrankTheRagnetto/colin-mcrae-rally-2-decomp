/* menu_map_point_to_screen - Turns a point of the map window into its place on the screen, following the box of the stage that is being zoomed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 pad[2]; s16 x, y, w, h; } Rc;
typedef struct { char pad[0x10]; u16 x, y; s16 w, h; char pad2[8]; s32 scale; } Obj;
typedef struct { s16 pad[2]; s16 w, h; } Scr;
extern Scr *D_80049A00;
extern Rc D_8007C928;
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
void menu_map_point_to_screen(Obj *arg0, s16 *arg1, s16 *arg2) {
    if (arg0->scale != 0x10000) {
        *arg1 = arg0->x + (math_mul_fixed(math_div_fixed((*arg1 - D_8007C928.x) << 0x10, D_8007C928.w << 0x10), arg0->w << 0x10) >> 0x10);
        *arg2 = arg0->y + (math_mul_fixed(math_div_fixed((*arg2 - D_8007C928.y) << 0x10, D_8007C928.h << 0x10), arg0->h << 0x10) >> 0x10);
    }
    *arg1 = (*arg1 * D_80049A00->w) / 640;
    *arg2 = ((*arg2 * D_80049A00->h) / 480) - 0xA;
}
