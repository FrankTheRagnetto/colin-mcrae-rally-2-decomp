/* gfx_upload_picture - Sends a picture from a loaded file to picture memory, with its colour table, and fills in a record of where it sits and how big it is, for drawing it later. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } RECT;
typedef struct {
    u8 u0, v0; u16 clut;
    u8 u1, v1; u16 tpage;
    u8 u2, v2;
    u8 u3, v3;
    RECT r;
    RECT c;
    s16 x, y, w, h;
    u16 mode;
    s16 pad;
} Tex;
typedef struct { u8 p[0x60]; u16 x, y; u8 q[0x2078]; u16 x2, y2; } Env;
extern Env *D_80049A00;
extern s32 D_80049EFC;
extern u8 D_80049F00;
extern u16 D_80049F04;
extern u16 D_80049F08;
extern RECT D_80058634;
extern Tex D_80058664[];
void gfx_reset_picture_list(void);
void sys_register_cleanup(void (*)(void), s32);
void *gfx_find_tim_palette(void *, s32 *, RECT *);
void *gfx_find_tim_pixels(void *, s32 *, RECT *);
s32 DrawSync_v2(s32);
void LoadImage(RECT *, void *);

static __inline__ Tex *Alloc(s32 w, s32 h) {
    Tex *t = 0;
    if (D_80049EFC < 90) {
        if (D_80049EFC == 0) sys_register_cleanup(gfx_reset_picture_list, 0);
        t = &D_80058664[D_80049EFC++];
        t->x = 0;
        t->y = 0;
        t->w = w;
        t->h = h;
        t->mode = 0;
    }
    return t;
}
static __inline__ u16 TPage(s32 tp, s32 abr, s32 x, s32 y) {    return ((tp & 3) << 7) | ((abr & 3) << 5) | ((y & 0x100) >> 4) | ((x & 0x3FF) >> 6) | ((y & 0x200) << 2);
}

#define G2(tp, abr, x, y) ((((tp)&0x3)<<7)|((abr)<<5)|(((y)&0x100)>>4)|(((x)&0x3C0)>>6)|(((y)&0x200)<<2))
#define G3(tp, abr, x, y) ((((tp)&0x3)<<7)|(((abr)&0x3)<<5)|(((y)&0x100)>>4)|(((x)&0x3C0)>>6)|(((y)&0x200)<<2))
#define G4(tp, abr, x, y) ((((tp)&0x3)<<7)|((abr)<<5)|(((y)&0x100)>>4)|(((x)&0x3ff)>>6)|(((y)&0x200)<<2))
#define GT(tp, abr, x, y) ((((tp)&0x3)<<7)|(((abr)&0x3)<<5)|(((y)&0x100)>>4)|(((x)&0x3ff)>>6)|(((y)&0x200)<<2))
static __inline__ void SetT(Tex *t, s32 abr) { t->tpage = GT(t->mode, abr, t->r.x, t->r.y); }
static __inline__ void SetT2(Tex *t, u8 abr) { t->tpage = GT(t->mode, abr, t->r.x, t->r.y); }
static __inline__ u16 TP4(s32 tp, s32 abr, s16 x, u16 y) { return ((tp & 3) << 7) | ((abr & 3) << 5) | (((s16)y & 0x100) >> 4) | ((x & 0x3C0) >> 6) | (((u16)y & 0x200) << 2); }
static __inline__ u16 TP3(u32 tp, s32 abr, s32 x, s32 y) { return ((tp & 3) << 7) | ((abr & 3) << 5) | (((s16)y & 0x100) >> 4) | ((x & 0x3C0) >> 6) | (((u16)y & 0x200) << 2); }
static __inline__ u16 TP2(s32 tp, s32 abr, s16 x, s16 y) { return ((tp & 3) << 7) | ((abr & 3) << 5) | (((s16)y & 0x100) >> 4) | ((x & 0x3C0) >> 6) | (((u16)y & 0x200) << 2); }
static __inline__ s32 I(s32 v) { return v; }
static __inline__ s32 AND(s32 v, s32 m) { return v & m; }
static __inline__ s32 A1(u16 v) { return (v & 3) << 7; }
static __inline__ s32 A2(s16 v) { return (v & 3) << 7; }
static __inline__ u16 A3(u16 v) { return (v & 3) << 7; }
static __inline__ s32 A4(u16 v) { return v & 3; }
static __inline__ u16 A5(u16 v) { return v & 3; }
static __inline__ u16 TA(u16 tp, s32 abr, s32 x, Tex *t) { return ((tp & 3) << 7) | (abr << 5) | (AND(t->r.y, 0x100) >> 4) | ((x & 0x3C0) >> 6) | ((t->r.y & 0x200) << 2); }
Tex *gfx_upload_picture(Tex *arg0, void *arg1, s32 arg2) {
    RECT cr;
    RECT r;
    s32 cmode;
    s32 mode;
    Tex *t;
    RECT *p;
    void *pix, *pal;
    s32 w, h;
    s32 m; u16 m2;
    s32 abr = 1;

    t = 0;
    if (arg1) {
        pal = gfx_find_tim_palette(arg1, &cmode, &cr);
        pix = gfx_find_tim_pixels(arg1, &mode, &r);
        p = &r;
        if (pix) {
            if (arg2 & 0x20) {
D_80058634 = r;
D_80058634.x = D_80049A00->x;
D_80058634.y = D_80049A00->y;
DrawSync_v2(0);
LoadImage(&D_80058634, pix);
p = &D_80058634;
D_80058634.x = D_80049A00->x2;
D_80058634.y = D_80049A00->y2;
                DrawSync_v2(0);
            } else {
                if (D_80049F00) {
                    D_80049F00 = 0;
                    r.x += D_80049F04;
                    r.y += D_80049F08;
                }
                DrawSync_v2(0);
            }
            LoadImage(p, pix);
            w = r.w << (2 - (mode & 3));
            h = r.h;
            if (pal) {
                DrawSync_v2(0);
                LoadImage(&cr, pal);
            }
            if (!(arg2 & 1)) return t;
            t = arg0;
            if (t == 0) t = Alloc(w, h);
            t->r = r;
            t->x = 0;
            t->y = 0;
            t->w = w;
            t->h = h;
{ s32 k; s16 tp; s32 x; s32 y; t->mode = mode & 3; t->v0 = t->v1 = t->r.y;
m2 = t->mode; tp = m2;x = t->r.x;
if (h) y = 0;
tp = (tp & 3) << 7;t->v2 = t->v3 = t->v0 + h - 1; tp |= abr << 5; tp |= AND(t->r.y, 0x100) >> 4; tp |= ((x & 0x3C0) >> 6); tp |= ((t->r.y & 0x200) << 2); t->tpage = tp;
k = 2 - t->mode; t->u0 = t->u2 = (t->r.x & 0x3F) << k;}
            t->u1 = t->u3 = t->u0 + w - 1;
            if (pal == 0) {
                t->c.x = 0;
                t->c.y = 0;
                t->c.w = 0;
                t->c.h = 0;
            } else {
                t->c = cr;
                t->clut = (t->c.y << 6) | ((t->c.x >> 4) & 0x3F);
            }
        }
    }
    return t;
}
