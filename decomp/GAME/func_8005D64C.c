/* gfx_check_sun_visible - Looks at the colour copied from the sun's position: nearly white means the sun is in view, a clear change to a darker colour means something hides it. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;
typedef struct { u8 r, g, b; } RGB;
typedef struct { s16 x, y, z; } SV;
extern s32 D_800D6AD8[];
extern u8 D_800D6AE4;
extern u16 D_800D8EF8;
extern SV D_800D8F00;
extern RGB D_800D8F08;
extern u8 D_800D8F0C;
s32 func_80045BF4(void);
void StoreImage(s32 *, u16 *);
void func_80028448(s32);
void func_800288BC(s32);

void gfx_check_sun_visible(void) {
    s32 t = func_80045BF4();
    u8 r, g, b;

    StoreImage(D_800D6AD8, &D_800D8EF8);
    func_80028448(0);
    if (t != 0) {
        func_800288BC(t);
    }
    r = (D_800D8EF8 & 0x1E) << 3;
    g = (D_800D8EF8 & 0x3C0) >> 2;
    b = (D_800D8EF8 & 0x7800) >> 7;
    if (r >= 0xF0 && g >= 0xF0 && b >= 0xF0) {
        D_800D8F08.r = r;
        D_800D8F08.g = g;
        D_800D8F08.b = b;
        D_800D8F0C = 1;
    } else {
        D_800D8F00.x = __builtin_abs(D_800D8F08.r - r);
        D_800D8F00.y = __builtin_abs(D_800D8F08.g - g);
        D_800D8F00.z = __builtin_abs(D_800D8F08.b - b);
        if (D_800D8F00.x > 20) {
            D_800D8F08.r = r;
            D_800D8F08.g = g;
            D_800D8F08.b = b;
            D_800D8F0C = 0;
        }
    }
    D_800D6AE4 = D_800D8F0C;
}
