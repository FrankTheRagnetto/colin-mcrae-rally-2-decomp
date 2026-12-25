/* movie_on_strip_decoded - Each time a vertical strip of a film frame has been unpacked, sends it to picture memory and asks for the next one; after the last strip it marks the frame complete and swaps to the other picture. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 p[4]; s16 w, h; } G;
typedef struct { u32 *a[2]; u32 *b[2]; Rect rect[2]; Rect slice; s32 aid, bid, rectid, done; } Dec;
extern G *D_80049A00;
extern s32 D_8005AD18;
extern u8 D_8005CEB4;
extern Dec D_8006E178;
void LoadImage(Rect *, u32 *);
void func_80028448(s32);
void func_800288BC(s32);
void func_80044FC4(void);
s32 func_80045BF4(void);
void DecDCTout(u32 *, s32);

void movie_on_strip_decoded(void) {
    s32 t;

    if (D_8005CEB4 != 0 && D_8005AD18 != 0) {
        func_80044FC4();
        D_8005AD18 = 0;
    }
    t = func_80045BF4();
    LoadImage(&D_8006E178.slice, D_8006E178.a[D_8006E178.aid]);
    func_80028448(0);
    if (t != 0) {
        func_800288BC(t);
    }
    D_8006E178.aid = D_8006E178.aid ? 0 : 1;
    D_8006E178.slice.x += D_8006E178.slice.w;
    if (D_8006E178.slice.x < D_8006E178.rect[D_8006E178.rectid].x + D_8006E178.rect[D_8006E178.rectid].w) {
        DecDCTout(D_8006E178.a[D_8006E178.aid], D_8006E178.slice.w * D_8006E178.slice.h / 2);
    } else {
        D_8006E178.done = 1;
        D_8006E178.rectid = D_8006E178.rectid ? 0 : 1;
        D_8006E178.slice.x = D_8006E178.rect[D_8006E178.rectid].x;
        D_8006E178.slice.y = D_8006E178.rect[D_8006E178.rectid].y + (D_80049A00->h - D_8006E178.rect[D_8006E178.rectid].h) / 2;
    }
}
