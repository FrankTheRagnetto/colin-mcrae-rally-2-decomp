/* gfx_set_background_dimmed - Turns the automatic background fill on or off and sets its colour, darkened to 60 percent of what is asked. */
#define OROR ||
typedef unsigned char u8; typedef signed char s8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 p0[0x78]; u8 on, r, g, b; u8 p1[0x2000]; } Buf;
typedef struct { u8 v; } B1;
extern Buf *D_80049A00;
static inline B1 round8(u8 x) { B1 y, z; y.v = x & 0xF8; z = y; if ((x & 7) >= 4) z.v = y.v + 8; return z; }

void gfx_set_background_dimmed(u8 arg0, u8 arg1, u8 arg2, u8 arg3) {
 {
B1 r, g, b;
s32 k; s32 d2 = 0;
r.v = arg1 * 3 / 5;
g.v = arg2 * 3 / 5;
b.v = arg3 * 3 / 5;
 r = round8(r.v);
g = round8(g.v);
b = round8(b.v);
D_80049A00[0].on = D_80049A00[1].on = arg0 == 1;
    D_80049A00[0].r = r.v;
D_80049A00[0].g = g.v;
D_80049A00[0].b = b.v;
do { D_80049A00[1].r = r.v; } while (0);
D_80049A00[1].g = g.v;
D_80049A00[1].b = b.v;

} 
}
