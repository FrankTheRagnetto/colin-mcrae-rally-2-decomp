/* menu_update_controller_choice - Keeps checking which of the two controllers are plugged in and greys out the missing one on the choice page. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad[0xC]; u32 flags; s32 unk10; } Item;
typedef struct { u8 pad[8]; Item items[1]; } Menu;
s32 pad_get_type();

void menu_update_controller_choice(Menu *arg0) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (pad_get_type(i) == -1) {
            arg0->items[i].flags &= ~0x10000;
        } else {
            arg0->items[i].flags |= 0x10000;
        }
    }
}
