/* hud_load_pace_note_pictures - Loads the eight pictures of the co-driver's arrows and warning sign. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u8 pad[0x20]; u16 w, h; } T;
typedef struct { s16 x, y, w, h; } RECT;
extern T *D_800DB2A0[8];
extern RECT D_800DB3B0;
T *gfx_load_picture(s32, s32);
void hud_load_pace_note_pictures(void) {
    s32 i;
    for (i = 0; i < 8; i++) D_800DB2A0[i] = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800DB3B0.x = 0;
    D_800DB3B0.y = 0;
    D_800DB3B0.w = D_800DB2A0[0]->w;
    D_800DB3B0.h = D_800DB2A0[0]->h;
}
