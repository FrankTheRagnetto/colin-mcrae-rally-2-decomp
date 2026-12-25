/* race_get_player_rally_result - Finds a player's latest result for a whole rally; gives nothing outside the two modes that have full rallies. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
extern s32 D_80050588;
typedef struct { s32 a[3]; s32 b; } S;
S *race_get_player_results(s32);
s32 *race_get_player_rally_result(s32 arg0) { S *p = race_get_player_results(arg0); switch (D_80050588) { case 0: case 1: return &p->b; } return NULL; }
