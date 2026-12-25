/* menu_get_stage_info_text - Gives the stage choice screen the fixed text it prints on the first line of the stage details. (a best reading, not sure) */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
extern s32 D_80099B04[][11];
s32 menu_get_stage_info_text(s32 arg0, s32 arg1) { return D_80099B04[arg0][arg1]; }
