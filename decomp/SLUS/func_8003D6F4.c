/* gfx_create_particle_pool - Reserves memory for the particles that can exist at once, marks them all unused and arranges for the memory to be given back later; does nothing if the kinds were not set first. */
typedef int s32; typedef unsigned int u32; typedef unsigned char u8;
typedef struct { u8 pad[0x38]; u32 lo : 24; u32 flag : 1; u32 hi : 7; u8 pad3C[0xC]; } E;
extern s32 D_8004B33C;
extern s32 D_8004B340;
extern s32 D_8004B344;
extern E *D_8004B348;
void *sys_alloc_memory(s32);
void sys_free_memory(void *);
void sys_register_cleanup();
void gfx_free_particle_pool();

void gfx_create_particle_pool(s32 arg0, s32 arg1) {
    E *e;
    s32 i;

    D_8004B348 = sys_alloc_memory(arg1 * sizeof(E));
    arg1 = arg1 + 4; /* artificial: no code, only moves the save of s1 after ra */
    arg1 = arg1 - 4;
    if (D_8004B344 == 0 || D_8004B348 == 0) {
        if (D_8004B348 != 0) {
            sys_free_memory(D_8004B348);
            D_8004B348 = 0;
        }
        D_8004B340 = 0;
        return;
    }
    D_8004B33C = arg0;
    D_8004B340 = arg1;
    for (i = 0, e = D_8004B348; i < D_8004B340; i++, e++) {
        e->flag = 0;
    }
    sys_register_cleanup(gfx_free_particle_pool, 0);
}
