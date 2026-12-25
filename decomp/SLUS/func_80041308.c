/* _spu_FiDMA - Sony library function (LIBSPU). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u8 p[0x1AA]; volatile u16 cnt; } Spu;
extern Spu *D_8004B730;
extern void (*volatile D_8004B768)(void);
extern s32 D_8004B780;
void _spu_Fw1ts(void);
void DeliverEvent(u32, u32);

static inline void w(void) { u32 t = 0; while (D_8004B730->cnt & 0x30) { if (++t > 0xF00) break; } }

void _spu_FiDMA(void) {
    register u32 t;

    if (D_8004B780 == 0) {
        _spu_Fw1ts();
    }
    D_8004B730->cnt &= ~0x30;
    w();
    if (D_8004B768 != NULL) {
        D_8004B768();
    } else {
        DeliverEvent(0xF0000009, 0x20);
    }
}

