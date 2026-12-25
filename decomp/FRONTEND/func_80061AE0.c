/* save_decode_profile_filename - Turns the seven coded letters at the end of a memory card file name back into the driver's name, birthday and identity numbers, so the list can be shown without opening each file. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s8 name[4]; u32 b0 : 8, b8 : 4, b12 : 4, b16 : 5, b21 : 1, b22 : 6, b28 : 4; } Rec;

void save_decode_profile_filename(Rec *rec, s8 *code) {
    s32 i;
    u32 v, w;
    u8 c0, c1, c2, c3, c4, c5, c6;

    for (i = 0; i < 8; i++) {
        if (code[i] == '~') {
            code[i] = '?';
        } else if (code[i] == '}') {
            code[i] = '*';
        } else if (code[i] == '|') {
            code[i] = ' ';
        } else if (code[i] == '{') {
            code[i] = '-';
        } else if (code[i] == 'z') {
            code[i] = '/';
        } else if (code[i] == 'y') {
            code[i] = '\\';
        }
        code[i] -= 0x20;
    }
    v = code[0] & 0x3F;
    v |= (code[1] & 0x3F) << 6;
    v |= (code[2] & 0x3F) << 12;
    v |= (code[3] & 0x3F) << 18;
    v |= (code[4] & 0x3F) << 24;
    v |= (u8)code[5] << 30;
    w = ((u8)code[5] & 0x3C) >> 2;
    w |= (code[6] & 0x3F) << 4;
    rec->name[0] = (v & 0x1F) + 'a';
    rec->name[1] = ((v >> 5) & 0x1F) + 'a';
    rec->name[2] = ((v >> 10) & 0x1F) + 'a';
    rec->name[3] = 0;
    rec->b16 = (v >> 15) & 0x1F;
    rec->b8 = (v >> 20) & 0xF;
    rec->b0 = v >> 24;
    rec->b12 = w & 0xF;
    rec->b22 = w >> 4;
    for (i = 0; i < 3; i++) {
        if (rec->name[i] == '{') {
            rec->name[i] = ' ';
        } else if (rec->name[i] == '|') {
            rec->name[i] = '.';
        } else if (rec->name[i] == '}') {
            rec->name[i] = 0;
        }
    }
}
