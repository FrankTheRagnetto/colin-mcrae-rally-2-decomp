/* hud_set_default_progress_shown - Copies into the general settings whether the stage progress readout is shown during the race; nothing seems to read this copy. (a best reading, not sure) */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0x18]; u32 lo : 29; u32 value : 1; u32 hi : 2; } State;
extern State D_8004C64C;

void hud_set_default_progress_shown(s32 arg0) {
    D_8004C64C.value = arg0;
}
