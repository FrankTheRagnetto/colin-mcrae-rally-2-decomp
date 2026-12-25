/* menu_check_controller_unchanged - Checks that the controller being set up is still the same kind; if not, returns to the choice page and answers no. The calibration page asks this at every step. */
typedef int s32;
extern s32 D_80090980;
extern s32 D_80090A84;
s32 pad_get_type();
void menu_request_page(s32);
s32 menu_get_controller_choice_page(void);

s32 menu_check_controller_unchanged(void) {
    if (pad_get_type(D_80090980) != D_80090A84) {
        menu_request_page(menu_get_controller_choice_page());
        return 0;
    }
    return 1;
}
