/* hud_draw_bar_speedo - Draws the bar version of the instruments: a rev bar that fills up, the gear letter and the speed in miles or kilometres per hour. On a split screen the bar is a plain two-colour strip. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s16 x, y, w, h; char p[0x30]; char env[4]; } Scr;
typedef struct { char p[0x20]; s16 w, h; } Img;
typedef struct { s8 r, g, b, a; } Col;
extern Scr *D_80049A00;
extern char D_80054B6C[];
typedef struct { s8 c[9]; } Str9;
extern Str9 D_8005BBF0;
extern char D_8005BBFC[], D_8005BC00[], D_8005BC04[], D_8005BC08[];
extern Img *D_800D7E48, *D_800D7E4C, *D_800D7E50;
extern Rect D_800D7E6C;
extern Col D_800D7E78, D_800D7E7C, D_800D7E80, D_800D7E84, D_800D7E88, D_800D7E8C, D_800D7E90;
extern u8 D_800D7EBC[];
extern s32 D_800E23EC[], D_800E23F8[], D_800E2410[];
s32 math_mul_fixed(s32, s32);
u8 gfx_is_split_stacked(void);
u8 hud_is_speed_in_mph(void);
u8 gfx_is_split_screen(void);
void gfx_draw_color_box(void *, Rect *, Col *, s32);
void gfx_draw_picture_part(Img *, Rect *, Rect *, Col *, s32, s32);
void sprintf(char *, char *, ...);
void text_draw_string(s32, char *, s16, s16, Col *, s32);
#define FX (math_mul_fixed(D_80049A00->w << 16, 0xF400) >> 16)
#define FY (math_mul_fixed(D_80049A00->h << 16, 0xF000) >> 16)
#define W130 (D_80049A00->w * 130 / 640)
#define H(n) (D_80049A00->h / (n))

static __inline__ s32 lerp(u8 *t, s32 v) { s32 i = v >> 16; return t[i] + (math_mul_fixed(v - (i << 16), (t[i + 1] - t[i]) << 16) >> 16); }
static __inline__ s32 lerp2(u8 *t, s32 v) { s32 i = v >> 16; t += i; return t[0] + (math_mul_fixed(v - (i << 16), (t[1] - t[0]) << 16) >> 16); }
static __inline__ s32 lerp3(u8 *t, s32 v) { s32 i = v >> 16; u8 *p = &t[i]; s32 a = *p++; return a + (math_mul_fixed(v - (i << 16), (*p - a) << 16) >> 16); }
static __inline__ s32 lerp4(u8 *t, s32 f) { return t[0] + (math_mul_fixed(f, (t[1] - t[0]) << 16) >> 16); }
static __inline__ s32 lerp5(u8 *t, s32 f) { s32 a = *t++; return a + (math_mul_fixed(f, (*t - a) << 16) >> 16); }

void hud_draw_bar_speedo(s32 arg0) {
    char buf[24];
    Str9 s;
    Rect src, dst;
    s32 x, y, pw, ph, v, i, a, b, c, f;

    s = D_8005BBF0;
    v = math_mul_fixed(0x250000, D_800E23F8[arg0]) - 0xA0000;
    y = x = 0;
    pw = D_800D7E50->w;
    ph = D_800D7E50->h;
    i = v >> 16;
    if (gfx_is_split_screen() && gfx_is_split_stacked() && arg0 == 0) y = 9; 
    else y -= 2; 
    if (gfx_is_split_screen()) {
        b = math_mul_fixed(D_800E23F8[arg0], 0x3C0000) >> 16;
        if (gfx_is_split_stacked()) {
            if (arg0 == 0) y += -D_80049A00->h / 2;
        } else {
            if (arg0 == 0) x += -D_80049A00->w / 2;
        }
        if (b > 0x34) {
            a = 0x34;
            b -= 0x34;
        } else {
            a = b;
            b = 0;
        }
        dst.x = x - W130 + FX;
        dst.y = y - H(12) + FY;
        dst.w = a;
        dst.h = H(24);
        gfx_draw_color_box(D_80049A00->env, &dst, &D_800D7E8C, 1);
        if (b != 0) {
            dst.x += dst.w;
            dst.w = b;
            gfx_draw_color_box(D_80049A00->env, &dst, &D_800D7E90, 1);
        }
        dst.x = -(W130) + (x + (-1)) + FX;
        dst.y = -(H(12)) + (y + (-1)) + FY;
        dst.w = 1;
        dst.h = H(24) + 2;
        gfx_draw_color_box(D_80049A00->env, &dst, &D_800D7E78, 1);
        dst.w = 0x3E;
        dst.h = 1;
        gfx_draw_color_box(D_80049A00->env, &dst, &D_800D7E78, 1);
        dst.x = -(W130) + (x + (0x3D)) + FX;
        dst.w = 1;
        dst.h = H(24) + 2;
        gfx_draw_color_box(D_80049A00->env, &dst, &D_800D7E78, 1);
        dst.x = x - 1 - W130 + FX;
        dst.y = H(24) - H(12) + y + FY;
        dst.w = 0x3E;
        dst.h = 1;
        gfx_draw_color_box(D_80049A00->env, &dst, &D_800D7E78, 1);
    } else {
        c = D_800D7EBC[i]; c += math_mul_fixed(v - (i << 16), (D_800D7EBC[i + 1] - c) << 16) >> 16;
        if (c > pw) c = pw;
        src.x = 0;
        src.y = 0;
        src.w = c;
        src.h = ph;
        dst.x = x + FX - D_800D7E6C.w + 5;
        dst.y = y + FY - D_800D7E6C.h + 1;
        dst.w = src.w;
        dst.h = src.h;
        if (src.w > 0) {
            gfx_draw_picture_part(D_800D7E4C, &src, &dst, &D_800D7E84, 0, 0);
            src.w += 2;
            if (src.w > pw) src.w = pw;
            dst.w += 2;
            gfx_draw_picture_part(D_800D7E48, &src, &dst, &D_800D7E88, 0, 0);
        }
        dst.x += dst.w;
        src.x += src.w;
        dst.w = src.w = D_800D7E50->w - src.w;
        if (src.w > 0) gfx_draw_picture_part(D_800D7E50, &src, &dst, &D_800D7E80, 0, 0);
    }
    { s32 t; t = FX + 1; dst.x = x + t; t = FY + 3; dst.y = y + t; }
    sprintf(buf, D_8005BBFC, s.c[D_800E23EC[arg0]]);
    dst.y -= 2;
    text_draw_string(8, buf, dst.x, dst.y, &D_800D7E78, 0x24);
    dst.x -= 0x67;
    dst.y += 3;
    if (hud_is_speed_in_mph()) sprintf(buf, D_8005BC00);
    else sprintf(buf, D_8005BC04);
    sprintf(D_80054B6C, D_8005BC08, buf, D_800E2410[arg0] >> 16);
    dst.y -= 4;
    text_draw_string(7, D_80054B6C, dst.x + 1, dst.y + 1, &D_800D7E7C, 0x21);
    text_draw_string(7, D_80054B6C, dst.x, dst.y, &D_800D7E78, 0x21);
}
