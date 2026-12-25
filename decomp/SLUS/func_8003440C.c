/* sys_request_state_change - Asks for a player's game state to move to the next one after an event, following a table; a more urgent request replaces a weaker one. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 a; u8 b; u8 c; u32 level:2; u32 rest:6; s32 unk4; } Ent;
typedef struct { u8 a; u8 b; u8 c; u8 d; } Map;
typedef struct { s32 unk0; Ent *ent; s32 unk8; Map *map; } Bank;

s32 sys_request_state_change(Bank *arg0, u8 arg1, u8 arg2, u32 arg3) {
    Ent *e = &arg0->ent[arg1];
    Map *m;
    u8 k;

    if (e->level == 3 || e->level < arg3) {
        for (m = arg0->map; *(s32 *)m != -1; m++) {
            k = m->a;
            if (k == e->a || k == 0xFF) {
                k = m->b;
                if ((k == e->b || k == 0xFF) && m->c == arg2) {
                    e->level = arg3;
                    k = m->d;
                    e->c = k;
                    return 1;
                }
            }
        }
    }
    return 0;
}
