/* SpuMalloc - Sony library function (LIBSPU). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u32 addr; u32 size; } Blk;
extern s32 D_8004A110;
extern s32 D_8004A114;
extern s32 D_8004B758;
extern s32 D_8004B760;
extern s32 D_8004B790;
extern s32 D_8004B794;
extern Blk *D_8004B798;
void _spu_gcSPU(void);
s32 SpuMalloc(s32 size) {
    s32 i, blk, rev, k;
    u32 na, ns, sz;
    i = 0;
    blk = -1;
    if (D_8004A110 == 0) rev = 0;
    else rev = (0x10000 - D_8004A114) << D_8004B758;
    if (size & ~D_8004B760) size += D_8004B760;
    size >>= D_8004B758;
    size <<= D_8004B758;
    if (D_8004B798[0].addr & 0x40000000) {
        blk = 0;
    } else {
        _spu_gcSPU();
        for (; i < D_8004B790; i++) {
            if ((D_8004B798[i].addr & 0x40000000) || ((D_8004B798[i].addr & 0x80000000) && D_8004B798[i].size >= size)) {
                blk = i;
                break;
            }
        }
    }
    if (blk == -1) return -1;
    if (D_8004B798[blk].addr & 0x40000000) {
        if (blk < D_8004B790 && D_8004B798[blk].size - rev >= size) {
            k = blk + 1;
            D_8004B794 = k;
            D_8004B798[k].addr = ((D_8004B798[blk].addr & 0x0FFFFFFF) + size) | 0x40000000;
            D_8004B798[k].size = D_8004B798[blk].size - size;
            D_8004B798[blk].size = size;
            D_8004B798[blk].addr &= 0x0FFFFFFF;
            _spu_gcSPU();
            return D_8004B798[blk].addr;
        }
    } else {
        sz = D_8004B798[blk].size;
        if (size < sz && D_8004B794 < D_8004B790) {
            u32 m = D_8004B798[blk].addr + size;
            na = D_8004B798[D_8004B794].addr;
            ns = D_8004B798[D_8004B794].size;
            D_8004B798[D_8004B794].addr = m | 0x80000000;
            D_8004B798[D_8004B794].size = sz - size;
            D_8004B798[D_8004B794 + 1].addr = na;
            D_8004B798[D_8004B794 + 1].size = ns;
            D_8004B794++;
        }
        D_8004B798[blk].size = size;
        D_8004B798[blk].addr &= 0x0FFFFFFF;
        _spu_gcSPU();
        return D_8004B798[blk].addr;
    }
    return -1;
}
