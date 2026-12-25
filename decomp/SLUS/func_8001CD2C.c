/* hud_set_default_codriver_signs - Copies into the general settings how the co-driver's signs are shown during the race; nothing seems to read this copy. (a best reading, not sure) */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0x18]; u32 lo : 24; u32 b24 : 2; u32 hi : 6; } Glob;
extern Glob D_8004C64C;

void hud_set_default_codriver_signs(s32 arg0) {
    D_8004C64C.b24 = arg0;
}
