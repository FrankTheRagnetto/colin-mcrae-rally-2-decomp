/* func_80041148 -  (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u16 p[0xD3]; u16 tsa; u16 fifo; u16 cnt; u16 q; u16 stat; } SPU;
extern volatile SPU *D_8004B730;
extern u16 D_8004B748;
extern u8 D_80048D68[], D_80048D88[], D_80048D9C[];
void sys_discard_debug_print(u8 *, u8 *);
void _spu_Fw1ts(void);
void func_80041148(u16 *arg0, u32 size) { u16 *p = arg0;
    u32 n;
    s32 i;
    u32 count;
    u16 cont;
    u16 st;
    st = D_8004B730->stat & 0x7FF;
    D_8004B730->tsa = D_8004B748;
    _spu_Fw1ts();
    while (size != 0) {
        n = size > 64 ? 64 : size;
        i = 0; if ((s32)n > 0) do {
            D_8004B730->fifo = *(p++); i+= 2;
        } while (i < (s32)n);
        cont = D_8004B730->cnt;
        D_8004B730->cnt = (cont & ~0x30) | 0x10;
        _spu_Fw1ts();
        count = 0;
        while (D_8004B730->stat & 0x400) {
            if (++count > 0xF00) {
                sys_discard_debug_print(D_80048D68, D_80048D88);
                break;
            }
        }
        _spu_Fw1ts();
        _spu_Fw1ts();
        size -= n;
    }
    cont = D_8004B730->cnt;
    D_8004B730->cnt = cont & ~0x30;
    count = 0;
    while ((D_8004B730->stat & 0x7FF) != st) {
        if (++count > 0xF00) {
            sys_discard_debug_print(D_80048D68, D_80048D9C);
            break;
        }
    }
}
