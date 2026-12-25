/* menu_draw_position_box_outline - Draws the thin outline of the little box that holds a driver's position in a results table. */

typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef struct 
{
  s16 x;
  s16 y;
  s16 w;
  s16 h;
} Rect;
typedef struct 
{
  s32 unk0;
  s16 w;
  s16 h;
  u8 pad8[0x30];
  u8 unk38[1];
} Scr;
extern Scr *D_80049A00;
extern u8 D_800D7198[];
extern Rect D_800DED5C;
extern s32 D_800E11D0;
extern s32 D_800E11D4;
volatile short gfx_draw_color_box(void *, Rect *, void *, s32);
void menu_draw_position_box_outline(s32 arg0, s32 arg1)
{
  D_800DED5C.x = (D_80049A00->w / 20) + 1;
  D_800DED5C.y = (((((D_80049A00->h * 128) / 480) + (((D_80049A00->h * 52) / 480) * arg0)) - D_800E11D0) + arg1) + D_800E11D4;
  D_800DED5C.w = (((D_80049A00->w * 66) / 640) - (D_80049A00->w / 20)) - 2;
  D_800DED5C.h = 1;
  gfx_draw_color_box(D_80049A00->unk38, &D_800DED5C, D_800D7198, 0);
  D_800DED5C.x = (D_80049A00->w / 20) + 1;
  D_800DED5C.y = (((((D_80049A00->h * 165) / 480) + (((D_80049A00->h * 52) / 480) * arg0)) - (D_800E11D0 + 1)) + arg1) + D_800E11D4;
  D_800DED5C.w = (((D_80049A00->w * 66) / 640) - (D_80049A00->w / 20)) - 2;
  D_800DED5C.h = 1;
  gfx_draw_color_box(D_80049A00->unk38, &D_800DED5C, D_800D7198, 0);
  D_800DED5C.x = ((D_80049A00->w * 66) / 640) - 1;
  D_800DED5C.y = (((((D_80049A00->h * 128) / 480) + (((D_80049A00->h * 52) / 480) * arg0)) - D_800E11D0) + arg1) + D_800E11D4;
  D_800DED5C.w = 1;
  D_800DED5C.h = ((D_80049A00->h * 165) / 480) - ((D_80049A00->h * 128) / 480);
  gfx_draw_color_box(D_80049A00->unk38, &D_800DED5C, D_800D7198, 0);
  D_800DED5C.x = D_80049A00->w / 20;
  D_800DED5C.y = (((((D_80049A00->h * 128) / 480) + (((D_80049A00->h * 52) / 480) * arg0)) - D_800E11D0) + arg1) + D_800E11D4;
  D_800DED5C.w = 1;
  D_800DED5C.h = ((D_80049A00->h * 165) / 480) - ((D_80049A00->h * 128) / 480);
  gfx_draw_color_box(D_80049A00->unk38, &D_800DED5C, D_800D7198, 0);
}
