/* menu_update - One step of the menus: updates the menu clock, then reads the controller and moves through the current menu. */
typedef int s32;
extern s32 D_8009A804;
extern s32 D_8009A808;
s32 sys_get_clock_hundredths(void);
s32 menu_get_wait_start_time(void);
void menu_read_pad_and_step(void);

void menu_update(void) {
    D_8009A808 = sys_get_clock_hundredths();
    D_8009A804 = D_8009A808 - menu_get_wait_start_time();
    menu_read_pad_and_step();
}
