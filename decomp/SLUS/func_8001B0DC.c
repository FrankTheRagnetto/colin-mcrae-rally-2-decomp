/* sys_load_program_part - Loads from the disc the part of the program needed now (start-up, menus, race setup, race) over the previous one, and hands it the free memory that is left. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { char *name; s32 arg; s32 slot; s32 unkC; u8 load; s32 (*init)(void); } Ov;
extern s32 D_800480C0[];
extern char D_80048138[], D_80048158[], D_8004815C[];
extern Ov D_80049084[];
extern u32 D_800490FC;
extern u8 D_80049100;
extern u8 D_80049101;
extern s32 D_80049104;
extern u8 D_80054B6C[];
void *loading_get_program_folder(void);
void gfx_set_polygon_buffer_size();
u8 cd_poll_file_load(void);
s32 cd_start_file_load();
void cd_wait_file_load(void);
void sys_wipe_memory(void);
void sys_forget_all_memory(void);
void sys_set_memory_area(s32, s32);
void puts(char *);

void sys_load_program_part(u32 arg0) {
    s32 size;
    s32 base;
    s32 end;
    Ov *o;

    D_80049100 = 1;
    if (arg0 < 5) {
        puts(D_80048138);
        {Ov *t = D_80049084; o = (Ov *)(arg0 * sizeof(Ov) + (u32)t); }
        puts(o->name);
        puts(D_80048158);
        if (arg0 != D_800490FC) {
            base = D_800480C0[o->slot];
            DrawSync_v2(0);
            gfx_free_polygon_buffers();
            sys_forget_all_memory();
            DrawSync_v2(0);
            VSync_v3(0);
            EnterCriticalSection();
            FlushCache();
            ExitCriticalSection();
            sprintf(D_80054B6C, D_8004815C, loading_get_program_folder(), o->arg);
            size = cd_start_file_load(D_80054B6C, base);
            if (o->load) {
                D_80049104 = 0;
                D_80049101 = 0;
                do {
                    do {
                        gfx_draw_loading_wipe();
                    } while (cd_poll_file_load());
                } while (D_80049101 < 0x50);
            } else {
                cd_wait_file_load();
            }
            if (size != 0) {
                size = (size + 3) & ~3;
                snd_start_up();
                D_800490FC = arg0;
                if (D_80049084[arg0].init) {
                    end = D_80049084[arg0].init();
                } else {
                    end = base + size;
                }
                sys_set_memory_area(end, 0x801FFF00);
                sys_wipe_memory();
                gfx_set_polygon_buffer_size(D_80049084[arg0].unkC);
            }
        }
    }
    D_80049100 = 0;
}
