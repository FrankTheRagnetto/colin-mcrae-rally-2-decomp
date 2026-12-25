/* hud_set_default_times_shown - Copies into the general settings whether the times are shown during the race; nothing seems to read this copy. (a best reading, not sure) */
typedef unsigned int u32; typedef int s32;
typedef struct { char pad[0x18]; u32 a:26; u32 b:1; u32 c:5; } S;
extern S D_8004C64C;
void hud_set_default_times_shown(s32 arg0) {
    D_8004C64C.b = arg0;
}
