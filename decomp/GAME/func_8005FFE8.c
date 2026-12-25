/* car_queue_mud_spot - Asks for one small mud spot at a given point of an area of the paintwork, unless that area is already full or it is not yet time for another. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 f0; s16 w, h; u8 p8[8]; u16 speed, lim, acc, n; u8 done, on; } E;
typedef struct { E *e; s8 x, y, n; } Q;
extern s32 D_800D6B28;
extern s32 D_800D6B2C;
extern E D_800D8FB8[];
extern Q D_800D9108[];

static inline u8 tick(E *e) {
    u8 r = 0;

    if (e->done == 0) {
        e->acc += e->speed;
        if (e->acc >= 0x100) {
            e->acc = 0;
            r = 1;
        }
    }
    return r;
}

static inline void step(s32 i) {

    if (D_800D8FB8[i].n >= D_800D8FB8[i].lim) {
        D_800D8FB8[i].done = 1;
    } else {
        D_800D8FB8[i].n++;
    }
}

void car_queue_mud_spot(s32 arg0, s32 arg1, s32 arg2) {
    E *e = &D_800D8FB8[arg0];
    s32 over, bottom, h;

    if (arg0 < D_800D6B2C && e->on && tick(e)) {
        if (arg1 >= 0 && arg2 >= 0 && arg1 < e->w * 4 - 4) {
            h = e->h;
            if (arg2 < h && D_800D6B28 < 16 && e != NULL) {
                D_800D9108[D_800D6B28].e = e;
                D_800D9108[D_800D6B28].x = arg1;
                D_800D9108[D_800D6B28].y = arg2;
                bottom = arg2 + 4;
                over = bottom - h;
                if (over > 0) {
                    D_800D9108[D_800D6B28].n = 4 - over;
                } else {
                    D_800D9108[D_800D6B28].n = 4;
                }
                step(arg0);
                D_800D6B28++;
            }
        }
    }
}
