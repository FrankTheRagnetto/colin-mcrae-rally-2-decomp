/* car_init_light_palettes - Remembers the original colours of a car's lamps from video memory, then blacks them out so the car starts with all its lights off. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { RECT a, b; u16 pa[16]; u16 pb[16]; u16 ca[16]; u16 cb[16]; u8 f[10]; s8 x9A; } Pal;
extern s32 D_800D6B10;
extern Pal *D_800D8F2C[];
void LoadImage(RECT *, u16 *);
void StoreImage(RECT *, u16 *);
void func_80028448(s32);

static inline void clear(s32 k) {
    Pal *p = D_800D8F2C[k];
    s32 i;

    for (i = 0; i < 16; i++) {
        p->cb[i] = 0x8000;
        p->ca[i] = 0x8000;
    }
    p->f[0] = 0;
    p->f[1] = 0;
    p->f[2] = 0;
    p->f[3] = 0;
    p->f[4] = 0;
    p->f[5] = 0;
    p->f[6] = 0;
    p->f[7] = 0;
    p->f[8] = 0;
    p->f[9] = 0;
}

static inline void upload(s32 k) {
    if (k < D_800D6B10) {
        Pal *p = D_800D8F2C[k];

        LoadImage(&p->a, p->ca);
        func_80028448(0);
        LoadImage(&p->b, p->cb);
        func_80028448(0);
    }
}

void car_init_light_palettes(s32 arg0, u16 arg1, u16 arg2, s8 arg3) {
    RECT a, b;
    Pal *p;
    s8 z;

    do {
    a.x = (arg1 & 0x3F) << 4;
    a.y = arg1 >> 6;
    a.w = 16;
    a.h = 1;
    } while (0);
    b.x = (arg2 & 0x3F) << 4;
    b.y = arg2 >> 6;
    b.w = 16;
    b.h = 1;
    p = D_800D8F2C[arg0];
    z = arg3;
    StoreImage(&a, p->pa);
    StoreImage(&b, p->pb);
    p->a = a;
    p->b = b;
    clear(arg0);
    upload(arg0);
    p->x9A = z;
    func_80028448(0);
}
