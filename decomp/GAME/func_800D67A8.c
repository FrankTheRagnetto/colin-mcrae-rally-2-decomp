/* gfx_alloc_weather - Reserves the memory for the weather, one set of records for each car in the race, and books its release for when the race closes. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern s8 D_800D8D9C;
extern void *D_800E3D30;
extern void *D_800E4224;
extern void *D_800E422C;
s32 gfx_free_weather(void);
void *sys_alloc_memory(s32);
void sys_register_cleanup(s32 (*)(void), s32);
void gfx_alloc_weather(s32 arg0) {
    D_800E422C = sys_alloc_memory(arg0 * 0x7C);
    D_800E3D30 = sys_alloc_memory(arg0 * 0xC);
    D_800E4224 = sys_alloc_memory(arg0 * 0x1C);
    D_800D8D9C = arg0;
    sys_register_cleanup(gfx_free_weather, 0);
}
