/* SpuFree - Sony library function (LIBSPU). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 a; s32 b; } E;
extern s32 D_8004B790;
extern E *D_8004B798;
void _spu_gcSPU(void);
#define T D_8004B798

void SpuFree(s32 arg0) {
    s32 i; s32 v; s32 n;
    i = 0;
    if (D_8004B790 > 0) {
      
      do {
        v = T[i].a;
        if (v & 0x40000000) goto end;
        if (v == arg0) {
            T[i].a = arg0 | 0x80000000;
            goto end;
        }
        } while (++i < D_8004B790);
    }
end:
    _spu_gcSPU();
}

