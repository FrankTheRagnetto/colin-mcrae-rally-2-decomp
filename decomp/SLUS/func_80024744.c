/* gfx_alloc_polygon_buffers - Reserves the two memory areas where the shapes of each picture are written, one per picture; if there is not enough room it takes the largest gap left and splits it in two. */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
typedef unsigned int u32;
typedef struct { u8 env[0x74]; u32 ot[0x802]; } Buf;
typedef struct { u16 unk0; u16 cur; u8 pad4[0x58]; Buf buf[2]; } Disp;
extern Disp *D_80049A00;
extern u8 *D_80049A04;
extern u8 *D_80049A08;
extern s32 D_80049A0C;
void gfx_free_polygon_buffers(void);
u8 *sys_alloc_memory_top(s32);
s32 sys_get_top_free_memory(void);
void gfx_begin_draw_lists(u32 *, s32);

void gfx_alloc_polygon_buffers(s32 arg0) {
    D_80049A0C = arg0;
    if (D_80049A04 != 0 && D_80049A08 != 0) {
        gfx_free_polygon_buffers();
    }
    D_80049A04 = sys_alloc_memory_top(D_80049A0C * 2);
    if (D_80049A04 == 0) {
        D_80049A0C = (sys_get_top_free_memory() - 0x800) / 2;
        D_80049A04 = sys_alloc_memory_top(D_80049A0C * 2);
    }
    D_80049A08 = D_80049A04 + D_80049A0C;
    if (D_80049A04 != 0 && D_80049A08 != 0) {
        gfx_begin_draw_lists(D_80049A00->buf[D_80049A00->cur].ot, 0x802);
    }
}
