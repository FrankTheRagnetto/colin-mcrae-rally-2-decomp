/* pad_get_any_buttons_held - Collects the buttons held on any connected controller, to know if anyone is pressing something. */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 id; s32 flags; u8 pad[0x64]; } Slot;
extern Slot D_80057EC4[];

s32 pad_get_any_buttons_held(void) {
    s32 ret;
    s32 i;

    ret = 0;
    for (i = 0; i < 8; i++) {
        if (D_80057EC4[i].id != -1) {
            ret |= D_80057EC4[i].flags;
        }
    }
    return ret;
}
