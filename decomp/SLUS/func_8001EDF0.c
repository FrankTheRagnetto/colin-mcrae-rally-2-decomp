/* save_get_profile_date - Gives the day, month and year kept in a player's profile, most likely the date of birth; without a profile it answers 69 for all three. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u32 a:18, id:4, c:10; u32 p[11]; } R;
typedef struct { u8 p0[0x14]; u32 a:8, b:4, x:4, c:5, y:11; u8 p18[0x634]; } Car;
extern R D_8004E050[];
extern Car D_8004E354[];

void save_get_profile_date(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3) {
    s32 i = D_8004E050[arg0].id;
    if (i != 0xF) {
        if (arg1 != NULL) *arg1 = D_8004E354[i].c;
        if (arg2 != NULL) *arg2 = D_8004E354[i].b;
        if (arg3 != NULL) *arg3 = D_8004E354[i].a;
    } else {
        if (arg1 != NULL) *arg1 = 0x45;
        if (arg2 != NULL) *arg2 = 0x45;
        if (arg3 != NULL) *arg3 = 0x45;
    }
}
