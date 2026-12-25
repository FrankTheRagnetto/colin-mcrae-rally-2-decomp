/* car_shift_gear_automatic - Automatic gearbox: picks the gear that keeps the engine just under its limit, waits a little between changes, and goes into reverse when you brake at a standstill. A damaged gearbox can skip a gear. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
#define ABS(x) ((x) < 0 ? -(x) : (x))
#define ABS2(x) ((x) >= 0 ? (x) : -(x))
typedef struct { s32 x, y, z; } V;
typedef struct {
    u8 pad0[0x1B2]; u8 gas, brake; u8 pad1B4[0x90]; s32 x244, x248, x24C; u8 pad250[0xCC];
    V r; u8 pad328[0x9C]; V vel; u8 pad3D0[0x378];
    s32 x748; u8 pad74C[0xC]; s32 x758; u8 pad75C[0x14]; s32 ratio[8]; s32 inv[8];
    u8 pad7B0[0x74]; s32 x824; u8 pad828[0x296];
    s8 gear, xABF, next, wait, dir, xAC3; u8 time; u8 padAC5[7]; s8 xACC[4]; u8 padAD0[0x2A];
    s8 xAFA; u8 padAFB[3]; u8 rev; u8 xAFF; u8 on;
} Car;
typedef struct { u8 pad0[0x278]; s32 x278; u8 pad27C[0x1EC]; u8 x468; } Ai;
static inline s32 i1(s32 x) { if (x < 0) return -x; return x; }
static inline s32 i2(s32 x) { if (x >= 0) return x; return -x; }
static inline s32 i3(s32 x) { return x >= 0 ? x : -x; }
extern Car *D_800DB580;
extern Ai *D_800DB584;
s32 math_mul_fixed(s32, s32);
s32 math_dot_product(V *, V *);

static inline u8 mayShift(s32 best) {
    u8 ok = 0;
    if ((D_800DB580->x824 >= 0 ? D_800DB580->x824 < 0x8000 : -D_800DB580->x824 < 0x8000) || best < D_800DB580->gear || D_800DB580->gas == 0) ok = 1;
    return ok;
}

static inline u8 mayTurn(s32 best) {
    u8 ok = 1;
    if (D_800DB580->wait != 0) {
        if ((D_800DB580->dir == 2 && best < D_800DB580->gear) || (D_800DB580->dir == 1 && best > D_800DB580->gear)) ok = 0;
    }
    return ok;
}

void car_shift_gear_automatic(void) {
    s32 i, v, max, best, base, t, spd, u, d, r;
    u8 slip;

    slip = 0;
    if (D_800DB580->on == 0) return;
    for (i = 0; i < 4; i++) {
        if (D_800DB580->xACC[i] == 0) {
            slip = 1;
            break;
        }
    }
    if (D_800DB580->wait > 0) D_800DB580->wait--;
    if (D_800DB580->rev == 0 && slip) {
        max = -0x27100000;
        best = 0;
        base = math_mul_fixed(D_800DB580->x758, D_800DB580->inv[D_800DB580->gear]);
        for (i = 1; i < 7; i++) {
            v = math_mul_fixed(base, D_800DB580->ratio[i]);
            if (v > max && (v < math_mul_fixed(D_800DB580->x748, 0xFAE1) || i == 6)) {
                max = v;
                best = i;
            }
        }
        if (best != D_800DB580->gear && mayShift(best) && mayTurn(best)) {
            D_800DB580->xAFA = 1;
            if (best > D_800DB580->gear) {
                D_800DB580->dir = 2;
            } else {
                D_800DB580->dir = 1;
            }
            D_800DB580->wait = 10;
            if (best > D_800DB580->gear && D_800DB584->x278 > 0xB333) {
                u = math_mul_fixed(D_800DB584->x278 - 0xB333, 0x3553F);
                if (u > 0x10000) u = 0x10000;
                else if (u < 0) u = 0;
                u = math_mul_fixed(u, 0x4CCC);
#define TT u
#define A ABS(D_800DB580->x244)
#define Z D_800DB580->x24C
                { s32 a = D_800DB580->x244, z = D_800DB580->x24C; a = ABS(a); if (z >= 0 ? a - z < 0 : a + z < 0) goto neg; goto pos; }
                neg: { s32 a = D_800DB580->x244, z = D_800DB580->x24C; a = ABS(a); if (z < 0) z = -z; d = z - a; goto end; }
                pos: { s32 a = D_800DB580->x244, z = D_800DB580->x24C; a = ABS(a); d = a - z; if (z < 0) d = a + z; }
                end:
                d %= 1025; d <<= 6; if (d < TT) {
                    if (best < 6) best++;
                }
            }
            D_800DB580->next = best;
            D_800DB580->time = D_800DB584->x468;
        }
    }
    spd = math_dot_product(&D_800DB580->vel, &D_800DB580->r);
    if (D_800DB580->brake != 0 && D_800DB580->gear == 1 && D_800DB580->gas == 0 && D_800DB580->x758 < 0x1999 && spd < 0x1999) {
        D_800DB580->next = 7;
        D_800DB580->xAFA = 1;
        D_800DB580->rev = 1;
        D_800DB580->time = D_800DB584->x468;
    } else if (D_800DB580->gas != 0 && D_800DB580->brake == 0 && D_800DB580->gear == 7) {
        D_800DB580->next = 1;
        D_800DB580->xAFA = 1;
        D_800DB580->rev = 0;
        D_800DB580->time = D_800DB584->x468;
    }
}
