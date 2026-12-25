/* ai_is_ghost_running - Tells whether the ghost car is currently driving its recorded run. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 a, b; } S;
extern S *D_800DE3A0;
u8 ai_is_ghost_running(void) { if (D_800DE3A0 != 0) { return D_800DE3A0->b; } return 0; }
