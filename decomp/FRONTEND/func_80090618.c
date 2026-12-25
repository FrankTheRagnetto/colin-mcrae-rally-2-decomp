/* menu_encode_record_code - Turns a packed record into a long number: scrambles it with three fixed strings of keyboard letters and adds up to five closing digits that include a check number. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
extern u8 D_80098D40[];
extern u8 D_80098D4C[];
extern u8 D_80098D58[];

void menu_encode_record_code(s32 arg0, u32 *arg1, u8 *arg2, u8 *arg3) {
    u8 b[4];
    s32 i;
    s32 n;
    u32 v;
    s32 sum;
    u16 sum2;
    s32 j;
    s32 chk;
    u16 w;
    s32 seed = *arg2;

    b[0] = *arg1;
    b[1] = *arg1 >> 8;
    b[2] = *arg1 >> 16;
    b[3] = *arg1 >> 24;
    for (i = 0; i < 4; i++) {
        b[i] += D_80098D40[i];
        b[i] += D_80098D4C[i];
        b[i] += D_80098D58[i];
        b[i] += D_80098D40[10 - i];
        b[i] += D_80098D40[10 - i];
        b[i] += D_80098D40[10 - i];
    }
    n = 0;
    v = ((b[3] << 24) + (b[2] << 16) + (b[1] << 8)) | b[0];
    sum = seed + D_80098D40[4] + D_80098D4C[4] + D_80098D58[4] + D_80098D40[6] + D_80098D4C[6] + D_80098D58[6];
    sum2 = sum;
    chk = v + (v >> 8) + (v >> 16) + (v >> 24) + sum + 1;
    if (arg0 > 0) {
        v ^= arg0;
        sum2 = sum ^ arg0;
    }
    while (v != 0) {
        arg3[n++] = v % 10 + '0';
        v /= 10;
    }
    w = (sum2 << 8) | (chk & 0xFF);
    for (j = 0; j < 5; j++) {
        arg3[n++] = w % 10 + '0';
        w /= 10;
    }
    arg3[n] = 0;
}
