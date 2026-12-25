/* save_reload_existing_file - Reads the saved data again from a file that must already be on the memory card, checks it if a checker is given, and copies it into memory; otherwise shows a message. */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
extern s32 D_80074A58;
extern s32 D_80074A5C;
extern s32 D_80074A60;
extern s32 D_80074A68;
extern u8 *D_80074A70;
extern s32 D_80074A74;
extern s32 D_80074A78;
extern u8 D_80074A7C;
extern u8 D_80074A7D;
extern s32 D_80074A80;
extern s32 D_80074A90;
extern s32 D_80074A94;
extern u8 D_80074AA4[];
extern u8 (*D_80074CAC)(u8 *);
extern u8 *D_80078534;
void sys_copy_memory(u8 *, u8 *, s32);
void sprintf();
u8 *sys_alloc_memory(s32);
void sys_free_memory(u8 *);
u8 *text_get_string(s32);
s32 save_read_card_data(s32, s32, u8 *, u16, u16);
s32 save_check_file_exists(s32, s32);

static inline void start(u8 *text, s32 cb, s32 time) {
    D_80074A80 = cb;
    D_80074A90 = time;
    D_80074A94 = 0;
    D_80078534 = D_80074AA4;
    sprintf(D_80074AA4, text, D_80074A60 + 1, D_80074A60 + 1);
    if (D_80074A90 > 0) {
        D_80074A90 *= 60;
    }
    D_80074A58 = 1;
    D_80074A5C = 1;
}

void save_reload_existing_file(void) {
    s32 r;
    u8 *p;

    r = save_check_file_exists(D_80074A68, D_80074A60);
    p = sys_alloc_memory((D_80074A78 + 0x7F) & ~0x7F);
    if (r == 1) {
        start(text_get_string(D_80074A7D ? 0x10B : 0x10C), 0x1F, -1);
        return;
    }
    if (r == 5) {
        start(text_get_string(0x11E), 0x1F, -1);
        return;
    }
    if (r == 4) {
        start(text_get_string(0x11E), 0x1F, -1);
        return;
    }
    if (r == 0) {
        r = save_read_card_data(D_80074A68, D_80074A60, p, D_80074A74, D_80074A78);
    }
    switch (r) {
    case 0:
        if (D_80074CAC != 0 && !D_80074CAC(p)) {
            start(text_get_string(0x101), 0x25, -1);
        } else {
            sys_copy_memory(D_80074A70, p, D_80074A78);
            D_80074A7C = 1;
            start(text_get_string(0x104), 4, 2);
        }
        break;
    case 1:
        start(text_get_string(D_80074A7D ? 0x10B : 0x10C), 0x25, -1);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 0x8000:
    default:
        start(text_get_string(0x101), 0x25, -1);
        break;
    }
    sys_free_memory(p);
}
