/* gfx_set_palette_see_through - Marks the colours of a 16-colour palette as solid or as able to be see-through, and builds a second palette of plain mid grey with the same outline. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { s32 p; s16 w, h; } G;
void DrawSync_v2(s32);
u16 *sys_alloc_memory(s32);
void StoreImage(RECT *, u16 *);
void LoadImage(RECT *, u16 *);
void sys_free_memory(u16 *);
extern G *D_80049A00;
extern u8 D_80049F00;
extern s32 D_80049F04;
extern s32 D_80049F08;

void gfx_set_palette_see_through(u16 arg0, s32 arg1) {
    RECT r;
    u16 *buf, *s, *d;
    s32 i, j;

    r.x = (arg0 & 0x3F) << 4;
    r.y = arg0 >> 6;
    r.w = 16;
    r.h = 2;
    if (D_80049F00 != 0) {
        r.x += D_80049F04;
        r.y += D_80049F08;
    }
    if (r.x >= D_80049A00->w) {
        buf = sys_alloc_memory(0x40);
        d = buf;
        DrawSync_v2(0);
        StoreImage(&r, buf);
        DrawSync_v2(0);
        for (j = 0; j < r.h; j++) {
            s = buf;
            for (i = 0; i < r.w; i++, s++, d++) {
                if (j == 0) {
                    if (arg1 & 1) {
                        *d = *s & 0x7FFF;
                    } else if ((arg1 & 2) && *d != 0) {
                        *d = *s | 0x8000;
                    } else {
                        *d = *s;
                    }
                } else {
                    if (*s == 0) {
                        *d = 0;
                    } else {
                        *d = 0xC210;
                    }
                }
            }
        }
        DrawSync_v2(0);
        LoadImage(&r, buf);
        DrawSync_v2(0);
        sys_free_memory(buf);
    }
}
