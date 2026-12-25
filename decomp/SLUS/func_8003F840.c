/* gfx_find_tim_pixels - Finds the image itself inside a picture in Sony's TIM format, skipping the colour table, with its place in video memory. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { s32 len; RECT r; } Block;
typedef struct { s32 id; s32 flag; u8 data[4]; } Tim;

void *gfx_find_tim_pixels(Tim *arg0, s32 *arg1, RECT *arg2) {
    u8 *p;
    Block *b;

    p = arg0->data;
    if (arg0->id == 0x10) {
        if (arg1 != NULL) {
            *arg1 = arg0->flag;
        }
        if (arg0->flag & 8) {
            p += *(s32 *)arg0->data;
        }
        b = (Block *)p;
        if (arg2 != NULL) {
            *arg2 = b->r;
        }
        b++;
    } else {
        b = NULL;
    }
    return b;
}
