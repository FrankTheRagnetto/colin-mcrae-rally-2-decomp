/* menu_reset_title_slides - Puts the sliding titles of twelve menus back to their starting state when the menus are loaded. (a best reading, not sure) */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { u8 pad0[0x60]; s32 step; u8 pad64[0xC]; s32 pos; } Anim;
typedef struct { u8 pad0[4]; s16 width; } Screen;
extern Screen *D_80049A00;
extern Anim D_8009AF90[];

void menu_reset_title_slides(void) {
    s32 i;

    for (i = 0; i < 12; i++) {
        D_8009AF90[i].pos = 0;
        D_8009AF90[i].step = (D_80049A00->width * 24) / 640;
    }
}
