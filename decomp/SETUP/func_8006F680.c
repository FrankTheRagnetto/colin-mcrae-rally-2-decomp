/* menu_service_update - Reads the controllers and moves the service area menus on; the second player uses their own controller if two are plugged in and players do not take turns. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
extern s32 D_80077CAC;
extern s32 D_80077CB0;
unsigned char race_is_taking_turns();
int pad_update_all();
int pad_get_state();
int pad_get_connected_mask();
int menu_step_page();
int menu_get_service_player();
void menu_service_update(void)
{
  s32 temp_v0;
  s32 var_s0;
  var_s0 = 0;
  D_80077CAC = D_80077CB0;
  pad_update_all();
  if ((menu_get_service_player() == 1) && (pad_get_connected_mask() >= 2U))
  {
    var_s0 = (race_is_taking_turns() & 0xFF) == 0;
  }
  temp_v0 = menu_step_page(D_80077CAC, *((s32 *) (((char *) pad_get_state(var_s0)) + 8)));
  if (temp_v0 != 0)
  {
    D_80077CB0 = temp_v0;
  }
}
