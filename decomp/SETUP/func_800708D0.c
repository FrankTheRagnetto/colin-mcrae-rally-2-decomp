/* menu_update_map_zoom - Moves the zoom of the chosen stage on the service-area map forward: its small marker grows into the full map window or shrinks back, then the little corner map fades in. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s16 x, y, w, h; } RC;
typedef struct {
    u8 p0[8]; RC a; RC cur;
    s32 f18, f1C, f20, f24, f28, f2C;
    u8 p30[0x10];
    s32 f40, f44, f48;
    u8 f4C, f4D, f4E, f4F;
} P;
typedef struct { s32 f0; RC r; } H;
extern s32 D_8007C818;
extern s8 D_8007C91C;
extern s32 D_8007C920;
extern H D_8007C928;
extern P D_8007C95C[];
s32 sys_get_clock_hundredths(void);
s32 math_div_fixed(s32, s32);
s32 math_mul_fixed(s32, s32);
s32 func_8003E284(s32);


void menu_update_map_zoom(void) {
    P *p;
    s32 t;

    if (D_8007C91C == -1) return;
    p = &D_8007C95C[D_8007C91C];
    if (p->f4D) {
        t = func_8003E284(math_div_fixed((sys_get_clock_hundredths() - p->f40) << 16, p->f24)) * 4;
        if (t > 0xFFFF) {
            p->f4D = 0;
            p->f20 = p->f1C;
            p->f44 = sys_get_clock_hundredths();
        } else {
            p->f20 = math_mul_fixed(p->f1C - p->f18, t) + p->f18;
        }
    }
    if (p->f20 == 0) {
        p->cur = p->a;
        p->f28 = 0;
        p->f2C = 0;
    } else if (p->f20 == 0x10000) {
        p->cur = D_8007C928.r;
        if (p->f4D == 0) {
            if (p->f28 != 0x10000) {
                p->f28 = 0x10000;
                p->f48 = sys_get_clock_hundredths();
            }
            if (p->f28 == 0x10000 && p->f2C != 0x10000) {
                p->f2C = math_div_fixed((sys_get_clock_hundredths() - p->f48) << 16, 0x640000);
                if (p->f2C > 0xFFFF) p->f2C = 0x10000;
            }
        } else {
            p->f28 = 0;
            p->f2C = 0;
        }
    } else {
        p->cur.x = p->a.x + (math_mul_fixed((D_8007C928.r.x - p->a.x) << 16, p->f20) >> 16);
        p->cur.y = p->a.y + (math_mul_fixed((D_8007C928.r.y - p->a.y) << 16, p->f20) >> 16);
        p->cur.w = p->a.w + (math_mul_fixed((D_8007C928.r.w - p->a.w) << 16, p->f20) >> 16);
        p->cur.h = p->a.h + (math_mul_fixed((D_8007C928.r.h - p->a.h) << 16, p->f20) >> 16);
        p->f28 = 0;
        p->f2C = 0;
    }
    t = math_div_fixed((sys_get_clock_hundredths() - D_8007C818) << 16, 0x4B0000);
    t -= ((t >> 16) << 16);
    D_8007C920 = t;
}
