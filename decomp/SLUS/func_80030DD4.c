/* gfx_fade_palette_to_grey - Recolours a picture's 16-colour palette towards grey by a given amount, from full colour to black and white. Black never becomes see-through by mistake. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s16 x, y, w, h; } R;
extern u8 D_80049F00;
extern s32 D_80049F04;
extern s32 D_80049F08;
void DrawSync_v2(s32);
u16 *sys_alloc_memory(s32);
void StoreImage(R *, u16 *);
void LoadImage(R *, u16 *);
s32 sys_free_memory(u16 *);

void gfx_fade_palette_to_grey(u16 arg0, s32 arg1) {
    R rc;
    
    u16 *buf;
    s32 i;
    u32 r, g, b, k, R0, G0, B0, x, y, z;

    if (arg1 < 0xFF) {
        rc.x = (arg0 & 0x3F) * 16;
        rc.y = (u16)arg0 >> 6;
        rc.w = 16;
        rc.h = 2;
        if (D_80049F00) {
            rc.x += D_80049F04;
            rc.y += D_80049F08;
        }
        buf = sys_alloc_memory(0x40);
        DrawSync_v2(0);
        StoreImage(&rc, buf);
        DrawSync_v2(0);
        for (i = 0; i < 16; i++) {
            u16 c = buf[i];
            if (c != 0) {
                r = (c & 0x1F) * 8;
                g = ((c >> 5) & 0x1F) * 8;
                b = ((c >> 10) & 0x1F) * 8;
                k = (r * 31 + g * 52 + b * 17) / 100;
                R0 = (r * arg1 + k * (0xFF - arg1)) / 255;
                G0 = (g * arg1 + k * (0xFF - arg1)) / 255;
                B0 = (b * arg1 + k * (0xFF - arg1)) / 255;
                R0 = R0 < 0x100 ? (R0 >> 3) & 0x1F : 0x1F;
                G0 = G0 < 0x100 ? (G0 >> 3) & 0x1F : 0x1F;
                B0 = B0 < 0x100 ? (B0 >> 3) & 0x1F : 0x1F;
                if (R0 == 0 && G0 == 0 && B0 == 0) {
                    B0 = 1;
                }
                buf[i] = (buf[i] & 0x8000) | (R0 | (G0 << 5) | (B0 << 10));
            }
        }
        DrawSync_v2(0);
        LoadImage(&rc, buf);
        DrawSync_v2(0);
        sys_free_memory(buf);
    }
}
