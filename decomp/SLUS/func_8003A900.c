/* SpuSetCommonAttr - Sony library function (LIBSPU). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s16 left, right; } Vol;
typedef struct { Vol volume; s32 reverb, mix; } Ext;
typedef struct { u32 mask; Vol mvol; Vol mvolmode; Vol mvolx; Ext cd; Ext ext; } Attr;
typedef struct { u16 p0[0xC0]; u16 mvolL, mvolR; u16 p184[0x13]; u16 cnt; u16 p1AC[2]; u16 cdL, cdR, extL, extR; } Spu;
extern Spu *D_8004B730;
void SpuSetCommonAttr(Attr *arg0) {
    u16 l = 0;
    s32 r = 0;
    s32 mode;
    u32 mask = arg0->mask;
    s32 all = mask == 0;
#define SIDE(BIT, MBIT, F, OUT, REG) \
    if (all || (mask & BIT)) { \
        if (all || (mask & MBIT)) { \
            switch (arg0->mvolmode.F) { \
            case 1: mode = 0x8000; break; \
            case 2: mode = 0x9000; break; \
            case 3: mode = 0xA000; break; \
            case 4: mode = 0xB000; break; \
            case 5: mode = 0xC000; break; \
            case 6: mode = 0xD000; break; \
            case 7: mode = 0xE000; break; \
            case 0: OUT = (u16)arg0->mvol.F; mode = 0; break; \
            default: OUT = (u16)arg0->mvol.F; mode = 0; break; \
            } \
        } else { \
            OUT = (u16)arg0->mvol.F; mode = 0; \
        } \
        if (mode != 0) { \
            s32 t = (u16)arg0->mvol.F; \
            if (arg0->mvol.F >= 0x80) OUT = 0x7F; \
            else { OUT = 0; if (arg0->mvol.F >= 0) OUT = t; } \
        } \
        D_8004B730->REG = (OUT & 0x7FFF) | mode; \
    }
    SIDE(1, 4, left, l, mvolL)
    SIDE(2, 8, right, r, mvolR)
    if (all || (mask & 0x40)) D_8004B730->cdL = arg0->cd.volume.left;
    if (all || (mask & 0x80)) D_8004B730->cdR = arg0->cd.volume.right;
    if (all || (mask & 0x400)) D_8004B730->extL = arg0->ext.volume.left;
    if (all || (mask & 0x800)) D_8004B730->extR = arg0->ext.volume.right;
#define FLAG(BIT, F, N) \
    if (all || (mask & BIT)) { \
        if (arg0->F == 0) D_8004B730->cnt &= ~N; \
        else D_8004B730->cnt |= N; \
    }
    FLAG(0x100, cd.reverb, 4)
    FLAG(0x200, cd.mix, 1)
    FLAG(0x1000, ext.reverb, 8)
    FLAG(0x2000, ext.mix, 2)
}
