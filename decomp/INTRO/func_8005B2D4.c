/* movie_play_file_intro - Plays one film clip from the disc from start to end with its sound; after a set number of pictures the player can skip it with Start or Cross. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { Rect disp, screen; u8 inter, rgb24, pad0, pad1; } DispEnv;
typedef struct { u8 min, sec, sector, track; } Loc;
typedef struct { s32 img[2]; s32 vlc[2]; Rect rect[2]; Rect slice; s32 imgid, vlcid, rectid, done; } Dec;
typedef struct { u8 pad0[4]; s16 w, h; u8 pad8[0x4150]; s8 x4158, x4159; } Scr;
extern Scr *D_80049A00;
extern u8 D_8005ADEC[];
extern u8 D_8005AE0C[];
extern u8 D_8005AE14[];
extern u8 D_8005AE30[];
extern u8 D_8005C180;
extern u8 D_8005C182;
extern u8 D_8005C183;
extern u8 D_8005C184;
extern s32 D_8005C188;
extern s32 D_8005C18C;
extern s32 D_8005C190;
extern s32 D_8005C1A4;
extern DispEnv D_8006D328;
extern u8 D_8006D348[];
extern s32 D_8006D3A4;
extern u8 D_8006D3B0[];
extern Loc D_8006D3C8;
extern Loc D_8006D3E0;
extern Dec D_8006D3E8;
extern s32 D_8006D424;
void movie_on_strip_decoded_intro();
void func_8002A944(s32);
void gfx_change_screen_mode(s32);
s32 sys_alloc_memory(s32);
void cd_find_file(s32, Loc *);
void sys_free_memory(s32);
void puts(u8 *);
void pad_update_all(void);
s32 pad_get_any_buttons_held(void);
void SetDefDispEnv(DispEnv *, s32, s32, s32, s32);
void SetDefDrawEnv(u8 *, s32, s32, s32, s32);
void func_800289EC(DispEnv *);
void func_8002892C(u8 *);
void func_800283B0(s32);
void snd_set_disc_volume(s32);
void CdDataCallback(s32);
void CdReadyCallback(s32);
s32 func_8003A140(s32, Loc *, s32);
void CdControlB(s32, u8 *, s32);
s32 func_80045AB4(s32);
void func_80045B64(s32, s32, s32, s32, s32);
void func_80045C88(s32, s32);
void func_80045D78(s32);
s32 movie_get_next_frame_intro(Dec *);
void DecDCTvlc(s32, s32);
void DecDCTReset(s32);
void DecDCTin(s32, s32);
void DecDCTout(s32, s32);
void DecDCToutCallback(void (*)());

static inline void setup(Dec *dec, s32 h) {
    if (D_8005C180) {
        dec->rect[0].x = 0;
        dec->rect[0].y = 0;
        dec->rect[0].w = 0x3C0;
        dec->rect[0].h = h;
        dec->rect[1].x = 0;
        dec->rect[1].y = h;
        dec->rect[1].w = 0x3C0;
        dec->rect[1].h = h;
        dec->slice.x = 0;
        dec->slice.y = 0;
        dec->slice.w = 24;
        dec->slice.h = h;
    } else {
        dec->rect[0].x = 0;
        dec->rect[0].y = 0;
        dec->rect[0].w = 0x280;
        dec->rect[0].h = h;
        dec->rect[1].x = 0;
        dec->rect[1].y = h;
        dec->rect[1].w = 0x280;
        dec->rect[1].h = h;
        dec->slice.x = 0;
        dec->slice.y = 0;
        dec->slice.w = 16;
        dec->slice.h = h;
    }
}

static inline void init(Loc *loc, void (*cb)()) {
    DecDCTReset(0);
    DecDCToutCallback(cb);
    func_80045C88(D_8006D424, 0x20);
    func_80045B64(D_8005C180, 1, -1, 0, 0);
    while (func_8003A140(0x15, loc, 0) == 0);
    while (func_80045AB4(0x1C0) == 0);
}

static inline void next(Dec *dec) {
    s32 cnt = 0x800000;
    s32 p;

    while ((p = movie_get_next_frame_intro(dec)) == 0) {
        if (--cnt == 0) {
            return;
        }
    }
    dec->vlcid = dec->vlcid ? 0 : 1;
    DecDCTvlc(p, dec->vlc[dec->vlcid]);
    func_80045D78(p);
}

static inline void sync(Dec *dec) {
    volatile u32 cnt = 0x800000;

    while (dec->done == 0) {
        if (--cnt == 0) {
            puts(D_8005AE30);
            dec->done = 1;
            dec->rectid = dec->rectid ? 0 : 1;
            dec->slice.x = dec->rect[dec->rectid].x;
            dec->slice.y = dec->rect[dec->rectid].y + (D_80049A00->h - dec->rect[dec->rectid].h) / 2;
        }
    }
    dec->done = 0;
}

void movie_play_file_intro(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    func_8002A944(0);
    gfx_change_screen_mode(0);
    puts(D_8005ADEC);
    if (D_8005C180 != 0) {
        D_8006D3E8.img[0] = sys_alloc_memory(0x3000);
        D_8006D3E8.img[1] = sys_alloc_memory(0x3000);
    } else {
        D_8006D3E8.img[0] = sys_alloc_memory(0x2000);
        D_8006D3E8.img[1] = sys_alloc_memory(0x2000);
    }
    D_8006D3E8.vlc[0] = sys_alloc_memory(0x28000);
    D_8006D3E8.vlc[1] = sys_alloc_memory(0x28000);
    D_8006D424 = sys_alloc_memory(0x10000);
    puts(D_8005AE0C);
    cd_find_file(arg0, &D_8006D3C8);
    D_8005C18C = arg1 - 10;
    D_8005C190 = arg2;
    D_8006D3E8.imgid = 0;
    D_8006D3E8.vlcid = 0;
    D_8006D3E8.rectid = 0;
    D_8006D3E8.done = 0;
    D_8006D3E0.min = D_8006D3C8.min;
    D_8006D3E0.sec = D_8006D3C8.sec;
    D_8006D3E0.sector = D_8006D3C8.sector;
    setup(&D_8006D3E8, 0x100);
    D_8005C182 = 0;
    D_8005C188 = 0;
    init(&D_8006D3E0, movie_on_strip_decoded_intro);
    next(&D_8006D3E8);
    D_8005C183 = 0;
    D_8005C184 = 0;
    snd_set_disc_volume((arg3 << 16) / 100);
    while (1) {
        DecDCTin(D_8006D3E8.vlc[D_8006D3E8.vlcid], D_8005C180 ? 3 : 2);
        DecDCTout(D_8006D3E8.img[D_8006D3E8.imgid], D_8006D3E8.slice.w * D_8006D3E8.slice.h / 2);
        next(&D_8006D3E8);
        sync(&D_8006D3E8);
        D_8005C1A4++;
        if (arg4) {
            func_8002A944(0);
        }
        D_8006D3A4 = D_8006D3E8.rectid ? 0 : 1;
        SetDefDispEnv(&D_8006D328, D_8006D3E8.rect[D_8006D3A4].x, D_8006D3E8.rect[D_8006D3A4].y, D_8006D3E8.rect[D_8006D3A4].w, D_8006D3E8.rect[D_8006D3A4].h);
        SetDefDrawEnv(D_8006D348, D_8006D3E8.rect[D_8006D3A4].x, D_8006D3E8.rect[D_8006D3A4].y, D_8006D3E8.rect[D_8006D3A4].w, D_8006D3E8.rect[D_8006D3A4].h);
        D_8006D328.screen.x = D_80049A00->x4158;
        D_8006D328.screen.y = D_80049A00->x4159;
        if (D_8005C180) {
            D_8006D328.rgb24 = D_8005C180;
            D_8006D328.disp.w = D_8006D328.disp.w * 2 / 3;
        }
        func_800289EC(&D_8006D328);
        func_8002892C(D_8006D348);
        if (D_8005C1A4 >= 2) {
            func_800283B0(1);
        }
        if (D_8005C182) {
            break;
        }
        if (D_8005C184) {
            pad_update_all();
            if (pad_get_any_buttons_held() & 0x4008) {
                D_8005C183 = 1;
                break;
            }
        }
    }
    snd_set_disc_volume(0);
    D_8006D3B0[0] = 0x80;
    CdControlB(14, D_8006D3B0, 0);
    DecDCToutCallback(0);
    CdDataCallback(0);
    CdReadyCallback(0);
    CdControlB(9, 0, 0);
    puts(D_8005AE14);
    sys_free_memory(D_8006D3E8.img[0]);
    sys_free_memory(D_8006D3E8.img[1]);
    sys_free_memory(D_8006D3E8.vlc[0]);
    sys_free_memory(D_8006D3E8.vlc[1]);
    sys_free_memory(D_8006D424);
    puts(D_8005AE0C);
}
