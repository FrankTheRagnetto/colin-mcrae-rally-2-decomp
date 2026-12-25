/* movie_on_strip_decoded_intro - Each time a vertical strip of the film picture is unpacked, copies it into video memory and asks for the next strip; after the last one it marks the picture complete and switches to the other screen buffer. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 img[2]; s32 vlc[2]; Rect rect[2]; Rect slice; s32 imgid, vlcid, rectid, done; } Dec;
typedef struct { u8 pad0[4]; s16 w, h; } Scr;
extern Scr *D_80049A00;
extern s32 D_8005AD18;
extern u8 D_8005C180;
extern Rect D_8006D408;
#define DEC ((Dec *)((u8 *)&D_8006D408 - 0x20))
void func_80044FC4(void);
s32 func_80045BF4(void);
void LoadImage(Rect *, s32);
void func_80028448(s32);
void func_800288BC(s32);
void DecDCTout(s32, s32);

void movie_on_strip_decoded_intro(void) {
    s32 id;

    if (D_8005C180 != 0 && D_8005AD18 != 0) {
        func_80044FC4();
        D_8005AD18 = 0;
    }
    id = func_80045BF4();
    LoadImage(&D_8006D408, DEC->img[DEC->imgid]);
    func_80028448(0);
    if (id != 0) {
        func_800288BC(id);
    }
    DEC->imgid = DEC->imgid ? 0 : 1;
    DEC->slice.x += DEC->slice.w;
    if (DEC->slice.x < DEC->rect[DEC->rectid].x + DEC->rect[DEC->rectid].w) {
        DecDCTout(DEC->img[DEC->imgid], DEC->slice.w * DEC->slice.h / 2);
    } else {
        DEC->done = 1;
        DEC->rectid = DEC->rectid ? 0 : 1;
        DEC->slice.x = DEC->rect[DEC->rectid].x;
        DEC->slice.y = DEC->rect[DEC->rectid].y + (D_80049A00->h - DEC->rect[DEC->rectid].h) / 2;
    }
}
