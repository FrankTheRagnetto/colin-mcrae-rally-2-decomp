/* menu_stop_all_slides - Marks all four slides and fades as finished; done when the knockout screen opens. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 a; u8 pad[0x2B]; } S;
extern S D_8004C4C4[];
void menu_stop_all_slides(void) {
    s32 i; s32 v = 5;
    for (i = 3; i >= 0; i--) D_8004C4C4[i].a = v;
}
