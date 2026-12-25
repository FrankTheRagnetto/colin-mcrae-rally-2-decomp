/* menu_draw_top_six_line - Draws the thin line under sixth place in the rally tables, separating those who go through to the next rally from the rest. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef struct 
{
  s16 x;
  s16 y;
  s16 w;
  s16 h;
} RECT;
typedef struct 
{
  s32 unk0;
  s16 w;
  s16 h;
  u8 a[0x30];
  s32 d[4];
} Scr;
extern Scr *D_80049A00;
extern u8 D_800D7198[];
extern RECT D_800DED5C;
extern u16 D_800E11D0;
unsigned int gfx_draw_color_box();
void menu_draw_top_six_line(s32 arg0)
{
  D_800DED5C.x = (D_80049A00->w * 32) / 640;
  D_800DED5C.y = ((((D_80049A00->h * 0x80) / 480) + (((D_80049A00->h * 0x34) / 480) * arg0)) - D_800E11D0) + ((D_80049A00->h * 0x2F) / 480);
  D_800DED5C.w = (D_80049A00->w * 0x240) / 640;
  D_800DED5C.h = 1;
  gfx_draw_color_box(D_80049A00->d, &D_800DED5C, D_800D7198, 0);
}
