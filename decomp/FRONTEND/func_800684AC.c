/* menu_draw_plain_list - Draws a very plain menu page: the title in the top part and the visible choices one under another, with no decoration. (a best reading, not sure) */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef struct 
{
  u16 a;
  u16 b;
  s16 w;
  s16 h;
} Mode;
typedef struct 
{
  s32 id : 16;
  u32 on : 1;
  u32 vis : 1;
  u32 hi : 14;
  u8 p[0x10];
} Item;
typedef struct 
{
  u8 *str;
  s16 id;
  s8 n;
  s8 sel;
  u8 p[0xC];
  Item it[1];
} Menu;
extern Mode *D_80049A00;
extern u8 D_80091974[];
extern u8 D_80091978[];
extern u8 D_8009197C[];
u8 *text_get_string(s32);
void menu_draw_elapsed_time(void);
void text_draw_string(s32, u8 *, s16, s32, u8 *, s32);
void menu_draw_plain_list(Menu *arg0)
{
  int new_var;
  s16 x = D_80049A00->w / 2;
  u8 i;
  u8 *s;
  menu_draw_elapsed_time();
  text_draw_string(1, text_get_string(arg0->id), x, 10, D_80091974, 10);
  for (i = 0; i < arg0->n; i++)
  {
    s32 y;
    s = text_get_string(arg0->it[i].id);
    y = (i * 20) + 100;
    if (arg0->it[i].vis)
    {
      if (arg0->sel == i)
      {
        new_var = 10;
        text_draw_string(1, s, x, y, D_80091974, new_var);
      }
      else
        if (arg0->it[i].on)
      {
        text_draw_string(1, s, x, y, D_80091978, 10);
      }
      else
      {
        text_draw_string(1, s, x, y, D_8009197C, 10);
      }
    }
  }

}
