/* menu_update_highlight_pulse - Makes the colour of the selected menu line pulse between mid grey and almost white, a little under twice a second. */
typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 r, g, b, a; } Col;
extern s16 D_80013140[];
extern Col D_8007CE48;
u32 sys_get_clock_hundredths(void);
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);


void menu_update_highlight_pulse(void) {
    s32 v, a, b, c;
    u32 n;

    n = sys_get_clock_hundredths() % 60;
    a = math_mul_fixed(math_div_fixed(n << 16, 0x3C0000), 0x1680000);
    b = a / 360;
    b = D_80013140[(b >> 4) & 0xFFF];
    v = math_mul_fixed(b * 4 + 0x10000, 0x8000);
    if (v < 0) {
        v = 0;
    } else if (v > 0x10000) {
        v = 0x10000;
    }
    a = math_mul_fixed(v, 0x680000) + 0x960000;
    c = a >> 16;
    D_8007CE48.r = D_8007CE48.g = D_8007CE48.b = c;
    D_8007CE48.a = 0xFF;
}
