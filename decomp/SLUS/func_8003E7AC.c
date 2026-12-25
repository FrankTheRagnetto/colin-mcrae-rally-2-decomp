/* func_8003E7AC -  (a best reading, not sure) */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;typedef short s16;
typedef struct { u8 x0, x1, len, x3, x4; } Act;
typedef struct {
    s32 x0; Act *act; u8 p0[0x20 - 8]; u8 *align; u8 p1[0x46 - 0x24]; u8 state; u8 p2[0x5D - 0x47]; u8 out[6]; u8 p3[0xE9 - 0x63]; u8 n;
} Pad;

s32 func_8003E7AC(Pad *pad) {
    s32 i, j, cnt, len;
    u8 *p;
    i = 0; if (pad->n) { do {
        p = pad->align;
        cnt = 0;
        for (j = 0; j < 6; j++) {
            if (*p++ == i) {
                cnt++;
            }
        }
        len = pad->act[i].len;
        p = pad->align;
        if (len == 0) {
            len = 1;
        }
        
        for (j = 0; j < 6; j++) {
            if (*p++ == i) {
                if (cnt < len) {
                    pad->out[j] = 0xFF;
                    cnt--;
                } else {
                    pad->out[j] = i;
                }
            }
        }
    i++; } while (i < pad->n); }
    pad->state = 0xFE;
    return 0;
}
