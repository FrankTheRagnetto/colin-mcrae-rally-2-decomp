/* _spu_init - Sony library function (LIBSPU). */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u16 volL, volR, pitch, addr, a, b, c, d; } Voice;
typedef struct {
    Voice v[24];
    u16 x180, x182, x184, x186, x188, x18A, x18C, x18E, x190, x192, x194, x196, x198, x19A, x19C, x19E;
    u16 x1A0, x1A2, x1A4, x1A6, x1A8, x1AA, x1AC, x1AE, x1B0, x1B2, x1B4, x1B6;
} Spu;
extern char D_80048D68[];
extern char D_80048D78[];
extern volatile Spu *D_8004B730;
extern s32 *D_8004B740;
extern u16 D_8004B748;
extern s32 D_8004B74C;
extern s32 D_8004B750;
extern s32 D_8004B754;
extern s32 D_8004B758;
extern s32 D_8004B75C;
extern s32 D_8004B760;
extern s32 D_8004B764;
extern volatile s32 D_8004B768;
extern volatile s32 D_8004B76C;
extern u8 D_8004B770[];
extern volatile u16 D_8005A878[];
void _spu_Fw1ts(void);

s32 _spu_init(s32 arg0) {
    u32 n;
    s32 i;

    *D_8004B740 |= 0xB0000;
    D_8004B74C = 0;
    D_8004B750 = 0;
    D_8004B748 = 0;
    D_8004B730->x180 = 0;
    D_8004B730->x182 = 0;
    D_8004B730->x1AA = 0;
    _spu_Fw1ts();
    D_8004B730->x180 = 0;
    D_8004B730->x182 = 0;
    n = 0;
    while (D_8004B730->x1AE & 0x7FF) {
        n++;
        if (n > 0xF00) {
            sys_discard_debug_print(D_80048D68, D_80048D78);
            break;
        }
    }
    D_8004B754 = 2;
    D_8004B758 = 3;
    D_8004B75C = 8;
    D_8004B760 = 7;
    D_8004B730->x1AC = 4;
    D_8004B730->x184 = 0;
    D_8004B730->x186 = 0;
    D_8004B730->x18C = 0xFFFF;
    D_8004B730->x18E = 0xFFFF;
    D_8004B730->x198 = 0;
    D_8004B730->x19A = 0;
    for (i = 0; i < 10; i++) {
        D_8005A878[i] = 0;
    }
    if (arg0 == 0) {
        D_8004B748 = 0x200;
        D_8004B730->x190 = 0;
        D_8004B730->x192 = 0;
        D_8004B730->x194 = 0;
        D_8004B730->x196 = 0;
        D_8004B730->x1B0 = 0;
        D_8004B730->x1B2 = 0;
        D_8004B730->x1B4 = 0;
        D_8004B730->x1B6 = 0;
        func_80041148(D_8004B770, 0x10);
        for (i = 0; i < 24; i++) {
            D_8004B730->v[i].volL = 0;
            D_8004B730->v[i].volR = 0;
            D_8004B730->v[i].pitch = 0x3FFF;
            D_8004B730->v[i].addr = 0x200;
            D_8004B730->v[i].a = 0;
            D_8004B730->v[i].b = 0;
        }
        D_8004B730->x188 = 0xFFFF;
        D_8004B730->x18A = 0xFF;
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        D_8004B730->x18C = 0xFFFF;
        D_8004B730->x18E = 0xFF;
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
    }
    D_8004B764 = 1;
    D_8004B730->x1AA = 0xC000;
    D_8004B768 = 0;
    D_8004B76C = 0;
    return 0;
}
