/* menu_open_controller_choice - When the choose-a-controller page opens, greys out each of the two that is not plugged in, and resets which player is in charge of the menus to the first. (a best reading, not sure) */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad[0xC]; u32 flags; s32 unk10; } Item;
typedef struct { u8 pad[8]; Item items[1]; } Menu;
s32 pad_get_type();
void menu_set_active_pad(s32);

void menu_open_controller_choice(Menu *arg0) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (pad_get_type(i) == -1) {
            arg0->items[i].flags &= ~0x10000;
        } else {
            arg0->items[i].flags |= 0x10000;
        }
    }
    menu_set_active_pad(0);
}
