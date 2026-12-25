/* car_build_lamp_colors - Makes the lamp colours of a car for this frame from their original colours and current brightness, for each side; half as bright when a damage mark is set. */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct {
    u8 pad0[0x10];
    u16 a[16], b[16], outA[16], outB[16];
    u8 lumA[4], lumB[4];
    u8 on0, on1, split;
} Obj;
typedef struct { u8 pad0[0x482]; u8 dim; } Car;
extern s32 D_800D6B10;
extern Obj *D_800D8F2C[];
Car *car_get_damage_record(s32);

static inline u16 scale(u16 c, u8 m) {
    u8 r, g, b;

    r = c & 0x1F;
    g = (c & 0x3E0) >> 5;
    b = (c & 0x7C00) >> 10;
    r = m * r / 256;
    g = m * g / 256;
    b = m * b / 256;
    return r | ((c & 0x8000) | (b << 10) | (g << 5));
}

static inline void applyA(Obj *o, u16 *src, s32 i, s32 e, u8 m) {
    for (; i < e; i++) o->outA[i] = scale(src[i], m);
}

static inline void applyB(Obj *o, u16 *src, s32 i, s32 e, u8 m) {
    for (; i < e; i++) o->outB[i] = scale(src[i], m);
}

static inline u8 merged(Obj *o) {
    if (o->split != 0) {
        if (o->on0 & 2) return 1;
        if (o->on1 & 2) return 1;
    }
    return 0;
}

void car_build_lamp_colors(s32 arg0) {
    s32 i, j, k, e;
    u8 flag, la, lb, t;
    Obj *o;
    Car *c;
    u16 *src;

    c = car_get_damage_record(arg0);
    flag = 0;
    if (arg0 < D_800D6B10) {
        o = D_800D8F2C[arg0];
        if (o->split != 0) { u8 t = flag; if (o->on0 & 2) t = 1; else if (o->on1 & 2) t = 1; flag = t; }
        for (j = 0; j < 4; j++) {
            k = j * 4; e = k + 4;
            la = o->lumA[j];
            lb = o->lumB[j];
            if (c->dim != 0) {
                la >>= 1;
                lb >>= 1;
            }
            if (j < 2 && o->split != 0 && !flag) src = o->a; else src = o->b;
            for (i = k; i < k + 4; i++) o->outA[i] = scale(src[i], la);
            for (i = k; i < k + 4; i++) o->outB[i] = scale(src[i], lb);
        }
    }
}
