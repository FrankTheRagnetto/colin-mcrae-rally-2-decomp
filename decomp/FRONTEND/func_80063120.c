/* save_list_card_profiles - Reads the contents of one memory card and lists the driver profiles of this game found on it, with the free space left. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s8 name[12]; s8 ext[10]; } Ent;
typedef struct { u16 n; Ent e[15]; } Dir;
typedef struct { s8 b[12]; } Name;
extern s32 D_8004DA20[];
extern s32 D_8004E048[];
extern Name D_8004FC94[][15];
extern s32 D_8004FDFC[];
extern s8 D_8005B06C[];
s32 save_check_card(s32);
Dir *sys_alloc_memory(s32);
void save_list_card_files(s32, void *);
s32 save_count_free_blocks(s32);
s32 strncmp(s8 *, s8 *, s32);
void save_decode_profile_filename(Name *, s8 *);
void sys_free_memory(void *);

s32 save_list_card_profiles(s32 arg0) {
    s32 r;
    Dir *d;
    s32 i;
    s32 ret;

    r = save_check_card(arg0);
    d = sys_alloc_memory(0x14C);
    if (r == 0) {
        save_list_card_files(arg0, d);
        D_8004DA20[arg0] = save_count_free_blocks(arg0);
    } else {
        d->n = 0;
        D_8004DA20[arg0] = 0;
    }
    D_8004FDFC[arg0] = 0;
    D_8004E048[arg0] = r;
    if (r == 0 || r == 4) {
        ret = 3;
    } else {
        ret = 4;
    }
    for (i = 0; i < d->n; i++) {
        Ent *p;
        s8 *q;
        s32 c;
        p = &d->e[i];
        if (strncmp(p->name, D_8005B06C, 0xC) == 0 && (c = p->ext[0], c != 0x20) && c != 0x2D) {
            q = (s8 *)(i * sizeof(Ent) + (u32)d);
            q += 14;
            save_decode_profile_filename(&D_8004FC94[arg0][D_8004FDFC[arg0]++], q);
        }
    }
    sys_free_memory(d);
    return ret;
}
