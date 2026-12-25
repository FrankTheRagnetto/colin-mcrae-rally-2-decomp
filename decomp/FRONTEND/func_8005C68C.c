/* menu_save_controller_options - Stores the switches of the controller settings page: stick steering, stick throttle, stick brake, swapped sticks and vibration. */
typedef int s32; typedef unsigned int u32;
typedef struct { s32 p0; u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; u32 rest : 26; s32 p8[16]; } Opt;
extern Opt *D_8009A424;
extern Opt D_8009A428;
s32 menu_get_line_value(void *, s32);

void menu_save_controller_options(void *arg0) {
    D_8009A428.b2 = menu_get_line_value(arg0, 1) != 0;
    D_8009A428.b1 = menu_get_line_value(arg0, 2) != 0;
    D_8009A428.b0 = menu_get_line_value(arg0, 3) != 0;
    D_8009A428.b5 = menu_get_line_value(arg0, 4) != 0;
    D_8009A428.b3 = menu_get_line_value(arg0, 5) != 0;
    *D_8009A424 = D_8009A428;
}
