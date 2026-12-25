/* save_read_file - Reads the wanted file from the memory card and chooses what to tell the player: loaded, damaged, no card, not found, or card not formatted. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
extern u8 D_80054B6C[];
extern u8 D_8005AEAC[];
extern s32 D_80090AAC;
extern s32 D_80090AB0;
extern s32 D_80090AB4;
extern s32 D_80090ABC;
extern u8 *D_80090AC4;
extern s32 D_80090AC8;
extern s32 D_80090ACC;
extern u8 D_80090AD0;
extern u8 D_80090AD1;
extern s32 D_80090AD4;
extern s32 D_80090AD8;
extern s32 D_80090AE0;
extern s32 D_80090AE4;
extern s32 D_80090AE8;
extern s32 D_80090AEC;
extern s32 D_80090AF0;
extern u8 D_80090AF5;
extern u8 D_80090AF8[];
extern u8 (*D_80090D00)(u8 *);
extern u8 D_80090D40;
extern u8 D_80090D41;
extern u8 *D_80090D50;
extern u8 *D_8009A570;
extern u8 *D_8009A574;
extern u8 *D_8009A57C;
void sys_fill_memory(u8 *, s32, s32);
void sys_copy_memory(u8 *, u8 *, s32);
void sprintf();
u8 *sys_alloc_memory(s32);
void sys_free_memory(u8 *);
u8 *text_get_string(s32);
s32 save_read_card_data(s32, s32, u8 *, u16, u16);
s32 save_count_free_blocks(s32);
void save_list_championships(void);

static inline void start(u8 *text, s32 cb, s32 time) {
    D_80090AD4 = cb;
    D_80090AE4 = time;
    D_80090AE8 = 0;
    D_8009A570 = D_80090AF8;
    sprintf(D_80090AF8, text, D_80090AB4 + 1, D_80090AB4 + 1);
    if (D_80090AE4 > 0) {
        D_80090AE4 *= 60;
    }
    D_80090AAC = 1;
    D_80090AB0 = 1;
}

static inline void ask(u8 *yes, u8 *no, s32 icon, s32 icon2, s32 def, s32 flag, u8 *text) {
    D_80090AD8 = icon;
    D_80090AE0 = icon2;
    D_80090AEC = def;
    D_80090AF0 = 2;
    D_80090AF5 = flag;
    D_8009A574 = yes;
    D_8009A57C = no;
    sprintf(D_80090AF8, text, D_80090AB4 + 1, D_80090AB4 + 1);
    D_8009A570 = D_80090AF8;
    D_80090AAC = 2;
    D_80090AB0 = 2;
}

static inline void state(s32 n) {
    D_80090AAC = n;
    D_80090AB0 = n;
}

void save_read_file(void) {
    u8 *p, *s;

    p = sys_alloc_memory((D_80090ACC + 0x7F) & ~0x7F);
    switch (save_read_card_data(D_80090ABC, D_80090AB4, p, D_80090AC8, D_80090ACC)) {
    case 0:
        if (D_80090D40 != 0 || D_80090D41 != 0) {
            sys_copy_memory(D_80090AC4, p, D_80090ACC);
            save_list_championships();
        } else if (D_80090D00 != 0 && !D_80090D00(p)) {
            start(text_get_string(0xEF), 0xB, -1);
        } else {
            sys_copy_memory(D_80090AC4, p, D_80090ACC);
            D_80090AD0 = 1;
            start(text_get_string(0xF2), 4, 2);
        }
        break;
    case 1:
        if (D_80090D41 != 0) {
            if (D_80090AD1 != 0) {
                start(text_get_string(0xF9), 0x12, -1);
            } else {
                start(text_get_string(0xFA), 0x12, -1);
            }
        } else {
            if (D_80090AD1 != 0) start(text_get_string(0xF9), 0xB, -1); else start(text_get_string(0xFA), 0xB, -1);
        }
        break;
    case 3:
    case 5:
    case 6:
    case 7:
    case 255:
    default:
        if (D_80090D41 != 0) {
            if (save_count_free_blocks(D_80090AB4) <= 0) {
                start(text_get_string(0xFF), 0x12, -1);
            } else {
                sys_fill_memory(D_80090AC4, 0, D_80090ACC);
                save_list_championships();
            }
        } else {
            start(D_80090D50, 0xB, -1);
        }
        break;
    case 4:
        if (D_80090D41 != 0) {
            sys_fill_memory(D_80090AC4, 0, D_80090ACC);
            save_list_championships();
        } else {
            s = text_get_string(0xFC);
            sprintf(D_80054B6C, D_8005AEAC, s, text_get_string(0xFD));
            ask(text_get_string(0x102), text_get_string(0x103), 5, 0xB, 0, 1, D_80054B6C);
            
        }
        break;
    case 2:
        start(text_get_string(0xEF), 0xB, -1);
        break;
    }
    sys_free_memory(p);
}
