/* hud_draw_needle_speedo - Draws the dial version of the instruments: a rev counter with a needle, the speed in figures, and the column of gears R N 1 to 6 with a sliding mark that flashes white on a gear change. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s8 v[9]; } Order;
typedef struct { s32 x, y; } P2;
typedef struct { u8 p0[4]; s16 w, h; u8 p8[0x30]; u8 ot[4]; } Env;
typedef struct { u8 p0[0x20]; u16 w, h; } Tex;
extern Env *D_80049A00;
extern Order D_8005BBF0;
extern char D_8005BBFC[];
extern char D_8005BC00[];
extern char D_8005BC10[];
extern Tex *D_800D7E3C;
extern void *D_800D7E44;
extern u8 D_800D7E74;
extern Col D_800D7E78;
extern u8 D_800D7E94[];
extern Col D_800D7E98;
extern Col D_800D7E9C;
extern Col D_800D7EA0;
extern Col D_800D7EA4;
extern s32 D_800D7EE0;
extern s32 D_800E23EC[];
extern s32 D_800E23F8[];
extern s32 D_800E2400[];
extern s32 D_800E2408[];
extern s32 D_800E2410[];
extern s32 D_800E2428[];
extern s32 D_800E2468;
extern s32 D_800E246C[];
extern s32 D_800E2474;
extern s32 D_800E2478[];
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
s32 sprintf(char *, char *, ...);
void hud_draw_rev_needle(P2 *, s32, s32, s32, s32, s32, s32, void *, s32);
void hud_draw_rev_dial(P2 *, s32, void *);
void gfx_draw_color_box(void *, RECT *, Col *, s32);
void text_draw_string(u8, char *, s32, s32, Col *, s32);
void gfx_draw_picture_part(Tex *, RECT *, RECT *, Col *, s32, s32);
#define FW(k) (math_mul_fixed(D_80049A00->w << 16, k) >> 16)
#define FH(k) (math_mul_fixed(D_80049A00->h << 16, k) >> 16)

void hud_draw_needle_speedo(s32 arg0, s32 arg1) {
    char buf[16];
    char num[8];
    char txt[16];
    Order ord = D_8005BBF0;
    P2 a;
    P2 b;
    RECT src;
    RECT dst;
    Col c0;
    Col c;
    Col c2;
    RECT r;
    s32 i;
    s32 m;
    s16 x;
    s32 font;

    sprintf(buf, D_8005BC10, D_800E2410[arg0] >> 16);
    sprintf(txt, D_8005BC00);
    c0 = D_800D7E98;
    D_800E2468 = 0x15553;
    if (D_80049A00->w != D_800E2474 || D_80049A00->h != D_800D7EE0) {
        s32 j;
        for (j = 0; j < 2; j++) {
            D_800E2400[j] = -1;
            D_800E2408[j] = 0;
        }
        D_800E2474 = D_80049A00->w;
        D_800D7EE0 = D_80049A00->h;
    }
    math_mul_fixed(math_div_fixed(D_800E2410[arg0] + D_800E246C[arg0], 0x640000), 0x09110000);
    a.x = 0xD532;
    a.y = 0xC447;
    b.x = 0xD333;
    b.y = 0xC348;
    x = 0x732 - (math_mul_fixed(D_800E23F8[arg0] + 0x1EB8, 0x0B330000) >> 16);
    hud_draw_rev_needle(&b, 0x100, 0xCC, -0x8CC, 0x1799, 0x18CC, x, D_800D7E94, arg1);
    hud_draw_rev_dial(&a, 0x3C01, D_800D7E44);
    hud_draw_rev_needle(&b, 0x100, 0x100, -0x8CC, 0x1799, 0x18CC, x, D_800D7E94, arg1);
    r.h = FH(0x886);
    r.w = FW(0x666);
    r.x = FW(0xF05A) - 5;
    m = D_800E23EC[arg0];
    if (m == 0) {
        c = D_800D7EA0;
    } else if (m == 1) {
        c = D_800D7EA4;
    } else {
        c = D_800D7E9C;
    }
    if (D_800E2428[arg0] > 0) {
        if (D_800E2428[arg0] >= 4) {
            c.r = 0xFF;
            c.g = 0xFF;
            c.b = 0xFF;
            c.a = D_800D7E74;
        } else {
            c.r += (0xFF - c.r) * D_800E2428[arg0] / 3;
            c.g += (0xFF - c.g) * D_800E2428[arg0] / 3;
            c.b += (0xFF - c.b) * D_800E2428[arg0] / 3;
            c.a += (D_800D7E74 - c.a) * D_800E2428[arg0] / 3;
        }
    }
    r.y = D_800E2478[arg0];
    c2 = c;
    c2.a >>= 1;
    gfx_draw_color_box(D_80049A00->ot, &r, &c2, 1);
    r.y = D_800E2400[arg0];
    gfx_draw_color_box(D_80049A00->ot, &r, &c, 1);
    font = 0;
    text_draw_string(4, buf, FW(0xF467), FH(0xC553), &D_800D7E78, 0x14);
    src.x = 0;
    src.y = 0;
    src.w = D_800D7E3C->w;
    src.h = D_800D7E3C->h;
    dst.x = FW(0xF38D);
    dst.x -= src.w / 2;
    dst.y = (D_80049A00->h * 0xCCED) >> 16;
    dst.w = src.w;
    dst.h = src.h;
    gfx_draw_picture_part(D_800D7E3C, &src, &dst, &D_800D7E78, 0, 0);
    for (i = 0; i < 8; i++) {
        sprintf(num, D_8005BBFC, ord.v[i]);
        text_draw_string(font, num, (s16)(FW(0xF38D) - 5), FH(0xB887 - i * 0xAE1), &D_800D7E78, 0x12);
    }
}
