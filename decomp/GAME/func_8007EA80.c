/* cam_prepare_trackside_view - When changing to the trackside view, handles the special trackside cameras that are really fixed to the car. (a best reading, not sure) */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s16 a, id; s32 b[26]; } S;
typedef struct { s16 a; u16 id; s32 b[26]; } U;
extern s32 D_800DAEB4[];
extern S *D_800DAEC4;
void cam_prepare_trackside_view(s32 arg0, u8 *arg1) {  if (D_800DAEC4[D_800DAEB4[*arg1]].id >= 0x3F5 && D_800DAEC4[D_800DAEB4[*arg1]].id < 0x40B) cam_prepare_on_car_view(arg1, arg0); else if (D_800DAEC4[D_800DAEB4[*arg1]].id < -0x3F5) { if (D_800DAEC4[D_800DAEB4[*arg1]].id >= -0x40B) cam_prepare_on_car_view(arg1, arg0); } }
