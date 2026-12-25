/* menu_find_line_index - Tells the position on the page of the line with a given tag, or -1 if there is none. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { u8 pad0[8]; s16 id; u8 padA; u8 value; u8 padC[8]; } Item;
typedef struct { u8 pad0[6]; s8 count; s8 cur; u8 pad8[8]; Item item[1]; } Menu;

s32 menu_find_line_index(Menu *arg0, s32 arg1) {
    s32 i;

    for (i = 0; i < arg0->count; i++) {
        Item *p = &arg0->item[i];

        if (p->id == arg1) {
            return i;
        }
    }
    return -1;
}
