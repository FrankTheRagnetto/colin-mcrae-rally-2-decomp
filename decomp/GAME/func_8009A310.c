/* pad_vibrate_on_road_surface - Shakes the controller to match the ground under the wheels: four kinds of surface with their own strength, stronger as the car goes faster. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u8 p0[0x72C]; s32 speed; u8 p730[0x31A]; s16 tyre[4]; u8 pA52[0x68]; s8 fABA; u8 pABB[0x49]; u8 ground[4]; } Car;
typedef struct { s32 f0; s32 flags; } Pad;
extern s32 D_800D6FC8[];
extern s16 D_800D6FD0[][4];
extern u8 D_800D6FE0;
void sys_fill_memory(void *, s32, s32);
Pad *pad_get_settings(s32);
void pad_start_vibration(s32, u8, u32, s32);
s32 rand(void);
Car *car_get(s32);
s8 car_get_pad_port(s32);
#define MIN(x, y) ((x) < (y) ? (x) : (y))
#define MIN2(x, y) ((x) > (y) ? (y) : (x))
static inline s32 mn(s32 x, s32 y) { return x < y ? x : y; }
static inline s32 mn2(s32 x, s32 y) { if (y < x) x = y; return x; }
void pad_vibrate_on_road_surface(s32 arg0) {
    s16 kind[4];
    u8 changed;
    s32 i, a, b, port, v, w, u;
    u32 lo;
    Car *c;
    a = 0;
    sys_fill_memory(kind, 0, 8);
    lo = 0xFF;
    c = car_get(arg0);
    b = 0;
    changed = 0;
    port = car_get_pad_port(c->fABA);
    if (D_800D6FE0 != 0 && port >= 0 && port < 2 && (pad_get_settings(port)->flags & 8)) {
        for (i = 0; i < 4; i++) {
            if (c->ground[i] != 0) {
                switch (c->tyre[i]) {
                case 17: case 18: case 22: case 23: case 24: case 25: case 30:
                    a += 0x28;
                    b += rand() * 3 / 32767 + 4;
                    if (lo > 3) lo = 3;
                    kind[i] = 0;
                    break;
                case 0: case 1: case 2: case 3: case 4: case 5: case 7: case 8: case 12: case 14: case 26: case 28: case 29:
                    a += 0x64;
                    b += rand() * 5 / 32767 + 4;
                    if (lo > 3) lo = 3;
                    kind[i] = 2;
                    break;
                case 15: case 16: case 19: case 20: case 21:
                    a += 0x78;
                    b += rand() * 5 / 32767 + 4;
                    if (lo > 4) lo = 4;
                    kind[i] = 3;
                    break;
                default:
                    a += 0x46;
                    b += rand() * 6 / 32767 + 4;
                    if (lo > 3) lo = 3;
                    kind[i] = 1;
                    break;
                }
            }
        }
        b /= 4;
        a /= 4;
        if (a > 0) {
            for (i = 0; i < 4; i++) {
                if (kind[i] != D_800D6FD0[arg0][i]) {
                    D_800D6FD0[arg0][i] = kind[i];
                    changed = 1;
                }
            }
            if (D_800D6FC8[arg0] % b == 0 || changed) {
                v = __builtin_abs(c->speed);
                w = MIN(0x10000, v);
 a = w * a >> 16;
                u = 0xFF;
                if (a < 0x100) u = a;
                pad_start_vibration(port, u, lo, 0);
            }
        }
        D_800D6FC8[arg0]++;
        if (D_800D6FC8[arg0] > 200) D_800D6FC8[arg0] = 0;
    }
}
