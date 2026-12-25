/* car_paint_mud_spots - Paints the waiting mud spots, each about 4 by 4 dots, straight onto the car's paintwork in picture memory, so the car really gets dirtier as it drives. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u16 v[4]; } Tab;
typedef struct { u16 x, y; } Pos;
typedef struct { Pos *pos; u8 dx, dy, n, x7; } Ent;
extern const Rect D_8005AE48;
extern const Tab D_8005AE50;
extern const Tab D_8005AE58;
extern const Tab D_8005AE60;
extern s32 D_800D6B28;
extern s32 D_800D6B2C;
extern u8 D_800D6B40;
extern u16 D_800D8FA8[];
extern Ent D_800D9108[];
void func_80028448(s32);
void LoadImage(Rect *, u16 *);
void StoreImage(Rect *, u16 *);
void func_800288BC(s32);
s32 func_80045BF4(void);

static inline void put(u16 *p, u32 m, u32 c) {
    *p = c | (*p & ~m);
}

void car_paint_mud_spots(u8 arg0) {
    if (D_800D6B2C > 0 && D_800D6B28 > 0) {
        Rect r = D_8005AE48;
        Tab off = D_8005AE50;
        Tab on = D_8005AE58;
        Tab mask = D_8005AE60;
        s32 saved;
        s16 i, j; s32 tmp;
        u16 m, c;
        u16 *p = D_800D8FA8, *end;

tmp = func_80045BF4();
        do { } while (0);
        i = 0;
        end = p + 8;
        saved = tmp;
        for (; i < D_800D6B28; i++) {
            s16 dy = D_800D9108[i].dy;
            s32 lo, hi;

            m = D_800D9108[i].dx;
            r.x = D_800D9108[i].pos->x + (s16)m / 4;
            r.y = D_800D9108[i].pos->y + dy;
            lo = m & 3;
            hi = 3 - lo;
            StoreImage(&r, D_800D8FA8);
            p = D_800D8FA8;
            func_80028448(0);
            for (j = 0; j < D_800D9108[i].n; j++) {
                m = mask.v[j];

                if (arg0) {
                    c = on.v[j];
                } else {
                    c = off.v[j];
                }
                if (end - 2 >= p) {
                    if (lo * 4) {
                        { u32 k = ~((u32)m << hi * 4); p[0] = ((u32)c << hi * 4) | (p[0] & k); }
                    }
                }
                if (end - 4 >= p) {
                    if (hi * 4) {
                        { u32 k = ~((u32)m >> lo * 4); p[1] = ((u32)c >> lo * 4) | (p[1] & k); }
                    }
                }
                p += 2;
            }
            LoadImage(&r, D_800D8FA8);
            func_80028448(0);
            D_800D6B40 = 1;
        }
        if (saved) {
            func_800288BC(saved);
        }
        D_800D6B28 = 0;
    }
}
