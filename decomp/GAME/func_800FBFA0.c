/* race_get_knockout_match - Gives the record of the knockout match being played now: its two drivers, their times and the winner. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 v[3]; } Rec;
typedef struct { u32 a : 3; u32 kind : 3; u32 b : 6; u32 idx : 4; u32 c : 16; Rec unk4; Rec unk10[2]; Rec unk28[4]; Rec unk58[1]; } State;
State *race_get_knockout_bracket(void);

Rec *race_get_knockout_match(void) {
    State *s = race_get_knockout_bracket();

    switch (s->kind) {
    case 1:
        return &s->unk58[s->idx];
    case 2:
        return &s->unk28[s->idx];
    case 3:
        return &s->unk10[s->idx];
    case 4:
        return &s->unk4;
    }
    return 0;
}
