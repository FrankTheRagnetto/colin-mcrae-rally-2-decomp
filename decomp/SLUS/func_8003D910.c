/* gfx_free_particle_pool - Clean-up of the particles: switches them all off and gives their memory back. */
typedef int s32; typedef unsigned int u32; typedef unsigned char u8;
typedef struct { u8 pad[0x38]; u32 flags; u8 pad2[0xC]; } T;
extern s32 D_8004B340;
extern T *D_8004B348;
void sys_free_memory(T *);

s32 gfx_free_particle_pool(void) {
    T *p = D_8004B348;
    s32 n = D_8004B340;
    s32 i;

    for (i = 0; i < n; i++, p++) {
        p->flags &= 0xFEFFFFFF;
    }
    if (D_8004B348 != 0) {
        sys_free_memory(D_8004B348);
        D_8004B348 = 0;
    }
    D_8004B340 = 0;
    return 1;
}
