/* save_encode_profile_filename - Packs a driver's name, birthday and identity numbers into seven letters that end the memory card file name, so each profile gets its own file. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s8 name[4]; u32 a : 8; u32 b : 4; u32 c : 4; u32 d : 5; u32 p : 1; u32 e : 6; u32 q : 4; } Rec;

void save_encode_profile_filename(Rec *arg0, s8 *arg1) {
    s8 buf[3];
    s32 i;
    u32 lo, hi;

    for (i = 0; i < 3; i++) {
        buf[i] = arg0->name[i];
        if (buf[i] == ' ') {
            buf[i] = '{';
        } else if (buf[i] == '.') {
            buf[i] = '|';
        } else if (buf[i] == 0) {
            buf[i] = '}';
        }
    }
    lo = (buf[0] - 'a');
    lo |= (buf[1] - 'a') << 5;
    lo |= (buf[2] - 'a') << 10;
    lo |= arg0->d << 15;
    lo |= arg0->b << 20;
    lo |= arg0->a << 24;
    hi = arg0->c;
    hi |= arg0->e << 4;
    arg1[0] = lo & 0x3F;
    arg1[1] = (lo >> 6) & 0x3F;
    arg1[2] = (lo >> 12) & 0x3F;
    arg1[3] = (lo >> 18) & 0x3F;
    arg1[4] = (lo >> 24) & 0x3F;
    arg1[5] = (lo >> 30) | ((hi & 0xF) << 2);
    arg1[6] = hi >> 4;
    arg1[7] = 0;
    for (i = 0; i < 8; i++) {
        arg1[i] += ' ';
        if (arg1[i] == '?') {
            arg1[i] = '~';
        } else if (arg1[i] == '*') {
            arg1[i] = '}';
        } else if (arg1[i] == ' ') {
            arg1[i] = '|';
        } else if (arg1[i] == '-') {
            arg1[i] = '{';
        } else if (arg1[i] == '/') {
            arg1[i] = 'z';
        } else if (arg1[i] == '\\') {
            arg1[i] = 'y';
        }
    }
    arg1[8] = 0;
}
