/* movie_play_file - Plays one film from the disc from start to end, with its sound, and lets the player skip it with a button once the first moments have passed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 p[4]; s16 w, h; u8 q[0x4150]; s8 f4158, f4159; } G;
typedef struct { u8 min, sec, sector, track; } Loc;
typedef struct { Loc pos; u32 size; u8 name[16]; } File;
typedef struct { u32 *a[2]; u32 *b[2]; Rect rect[2]; Rect slice; s32 aid, bid, rectid, done; } Dec;
typedef struct { Rect disp, screen; u8 inter, rgb24, pad0, pad1; } Disp;
extern G *D_80049A00;
extern u8 D_8005AE7C[], D_8005AE9C[], D_8005AEA4[], D_8005AEC0[];
extern u8 D_8005CEB4;
extern u8 D_8005CEB6;
extern u8 D_8005CEB7;
extern u8 D_8005CEB8;
extern s32 D_8005CEBC;
extern s32 D_8005CEC0;
extern s32 D_8005CEC4;
extern s32 D_8005CED8;
extern Disp D_8006E0B8;
extern u8 D_8006E0D8[];
extern s32 D_8006E134;
extern u8 D_8006E140[];
extern File D_8006E158;
extern Loc D_8006E170;
extern Dec D_8006E178;
extern u32 *D_8006E1B4;
void movie_on_strip_decoded(void);
void func_8002A944(s32);
void gfx_change_screen_mode(s32);
void puts(u8 *);
void *sys_alloc_memory(s32);
void cd_find_file(s32, File *);
void sys_free_memory(void *);
void pad_update_all(void);
s32 pad_get_any_buttons_held(void);
void SetDefDispEnv(Disp *, s32, s32, s32, s32);
void SetDefDrawEnv(u8 *, s32, s32, s32, s32);
void func_800289EC(Disp *);
void func_8002892C(u8 *);
void func_800283B0(s32);
void snd_set_disc_volume(s32);
void CdControlB(s32, u8 *, s32);
void CdDataCallback(s32);
void CdReadyCallback(s32);
void DecDCTin(u32 *, s32);
void DecDCTout(u32 *, s32);
void DecDCToutCallback(void (*)(void));

static __inline__ void Kick(Loc *loc) {
    while (func_8003A140(0x15, loc, 0) == 0) ;
    while (func_80045AB4(0x1C0) == 0) ;
}

static __inline__ void Init(Loc *loc, void (*cb)(void)) {
    DecDCTReset(0);
    DecDCToutCallback(cb);
    func_80045C88(D_8006E1B4, 0x20);
    func_80045B64(D_8005CEB4, 1, -1, 0, 0);
    Kick(loc);
}

static __inline__ void NextVlc(Dec *dec) {
    s32 cnt = 0x800000;
    u32 *next;
    while ((next = movie_get_next_frame(dec)) == 0) {
        if (--cnt == 0) return;
    }
    dec->bid = dec->bid ? 0 : 1;
    DecDCTvlc(next, dec->b[dec->bid]);
    func_80045D78(next);
}

static __inline__ void Sync(Dec *dec) {
    volatile u32 cnt = 0x800000;
    while (dec->done == 0) {
        if (--cnt == 0) {
            puts(D_8005AEC0);
            dec->done = 1;
            dec->rectid = dec->rectid ? 0 : 1;
            dec->slice.x = dec->rect[dec->rectid].x;
            dec->slice.y = dec->rect[dec->rectid].y + (D_80049A00->h - dec->rect[dec->rectid].h) / 2;
        }
    }
    dec->done = 0;
}

static __inline__ void CpLoc(Loc *a, Loc *b) { a->min = b->min; a->sec = b->sec; a->sector = b->sector; }

void movie_play_file(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    func_8002A944(0);
    gfx_change_screen_mode(0);
    puts(D_8005AE7C);
    if (D_8005CEB4) {
        D_8006E178.a[0] = sys_alloc_memory(0x3000);
        D_8006E178.a[1] = sys_alloc_memory(0x3000);
    } else {
        D_8006E178.a[0] = sys_alloc_memory(0x2000);
        D_8006E178.a[1] = sys_alloc_memory(0x2000);
    }
    D_8006E178.b[0] = sys_alloc_memory(0x28000);
    D_8006E178.b[1] = sys_alloc_memory(0x28000);
    D_8006E1B4 = sys_alloc_memory(0x10000);
    puts(D_8005AE9C);
    cd_find_file(arg0, &D_8006E158);
do {
    D_8005CEC0 = arg1 - 10;
    D_8005CEC4 = arg2;
    D_8006E178.aid = 0;
    D_8006E178.bid = 0;
    D_8006E178.rectid = 0;
    D_8006E178.done = 0;
    D_8006E170.min = D_8006E158.pos.min;
    D_8006E170.sec = D_8006E158.pos.sec;
    D_8006E170.sector = D_8006E158.pos.sector;
} while (0);
{ s32 h;
    if (D_8005CEB4) {
        h = 0x100;
        D_8006E178.rect[0].w = 0x3C0;
        D_8006E178.rect[1].w = 0x3C0;
        D_8006E178.rect[0].x = 0;
        D_8006E178.rect[0].y = 0;
        D_8006E178.rect[0].h = h;
        D_8006E178.rect[1].x = 0;
        D_8006E178.rect[1].y = h;
        D_8006E178.rect[1].h = h;
        D_8006E178.slice.x = 0;
        D_8006E178.slice.y = 0;
        D_8006E178.slice.w = 0x18;
        D_8006E178.slice.h = h;
    } else {
        h = 0x100;
        D_8006E178.rect[0].w = 0x280;
        D_8006E178.rect[1].w = 0x280;
        D_8006E178.rect[0].x = 0;
        D_8006E178.rect[0].y = 0;
        D_8006E178.rect[0].h = h;
        D_8006E178.rect[1].x = 0;
        D_8006E178.rect[1].y = h;
        D_8006E178.rect[1].h = h;
        D_8006E178.slice.x = 0;
        D_8006E178.slice.y = 0;
        D_8006E178.slice.w = 0x10;
        D_8006E178.slice.h = h;
    }
}
    D_8005CEB6 = 0;
    D_8005CEBC = 0;
    Init(&D_8006E170, movie_on_strip_decoded);
    NextVlc(&D_8006E178);
    D_8005CEB7 = 0;
    D_8005CEB8 = 0;
    snd_set_disc_volume((arg3 << 16) / 100);
    while (1) {
        DecDCTin(D_8006E178.b[D_8006E178.bid], D_8005CEB4 ? 3 : 2);
        DecDCTout(D_8006E178.a[D_8006E178.aid], D_8006E178.slice.w * D_8006E178.slice.h / 2);
        NextVlc(&D_8006E178);
        Sync(&D_8006E178);
        D_8005CED8++;
        if (arg4) {
            func_8002A944(0);
        }
        D_8006E134 = D_8006E178.rectid ? 0 : 1;
        SetDefDispEnv(&D_8006E0B8, D_8006E178.rect[D_8006E134].x, D_8006E178.rect[D_8006E134].y, D_8006E178.rect[D_8006E134].w, D_8006E178.rect[D_8006E134].h);
        SetDefDrawEnv(D_8006E0D8, D_8006E178.rect[D_8006E134].x, D_8006E178.rect[D_8006E134].y, D_8006E178.rect[D_8006E134].w, D_8006E178.rect[D_8006E134].h);
        D_8006E0B8.screen.x = D_80049A00->f4158;
        D_8006E0B8.screen.y = D_80049A00->f4159;
        if (D_8005CEB4) {
            D_8006E0B8.rgb24 = D_8005CEB4;
            D_8006E0B8.disp.w = D_8006E0B8.disp.w * 2 / 3;
        }
        func_800289EC(&D_8006E0B8);
        func_8002892C(D_8006E0D8);
        if (D_8005CED8 >= 2) {
            func_800283B0(1);
        }
        if (D_8005CEB6) break;
        if (D_8005CEB8) {
            pad_update_all();
            if (pad_get_any_buttons_held() & 0x4008) {
                D_8005CEB7 = 1;
                break;
            }
        }
    }
    snd_set_disc_volume(0);
    D_8006E140[0] = 0x80;
    CdControlB(0xE, D_8006E140, 0);
    DecDCToutCallback(0);
    CdDataCallback(0);
    CdReadyCallback(0);
    CdControlB(9, 0, 0);
    puts(D_8005AEA4);
    sys_free_memory(D_8006E178.a[0]);
    sys_free_memory(D_8006E178.a[1]);
    sys_free_memory(D_8006E178.b[0]);
    sys_free_memory(D_8006E178.b[1]);
    sys_free_memory(D_8006E1B4);
    puts(D_8005AE9C);
}
