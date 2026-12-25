/* save_read_card_file - Reads the saved-game file from the memory card and decides what follows: show the four slots, offer to format, or show the message for no card, no room or a failed read. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 D_80054B6C[];
extern u8 D_8005AE38[];
extern s32 D_80074A58;
extern s32 D_80074A5C;
extern s32 D_80074A60;
extern s32 D_80074A68;
extern s32 D_80074A70;
extern s32 D_80074A74;
extern s32 D_80074A78;
extern u8 D_80074A7C;
extern u8 D_80074A7D;
extern s32 D_80074A80;
extern s32 D_80074A84;
extern s32 D_80074A8C;
extern s32 D_80074A90;
extern s32 D_80074A94;
extern s32 D_80074A98;
extern s32 D_80074A9C;
extern s8 D_80074AA1;
extern u8 D_80074AA4[];
extern u8 (*D_80074CAC)(u8 *);
extern u8 D_80074CEC;
extern u8 D_80074CED;
extern u8 *D_80074CFC;
extern u8 *D_80078534;
extern u8 *D_80078538;
extern u8 *D_80078540;
u8 *sys_alloc_memory(s32);
s32 save_read_card_data(s32, s32, u8 *, u16, u16);
void sys_copy_memory(s32, u8 *, s32);
void sys_fill_memory(s32, s32, s32);
void save_build_slot_labels(void);
u8 *text_get_string(s32);
void sprintf();
s32 save_count_free_blocks(s32);
void sys_free_memory(u8 *);

static inline void Show(u8 *text, s32 kind, s32 secs) {
    D_80074A80 = kind;
    D_80074A90 = secs;
    D_80074A94 = 0;
    D_80078534 = D_80074AA4;
    sprintf(D_80074AA4, text, D_80074A60 + 1, D_80074A60 + 1);
    if (D_80074A90 > 0) {
        D_80074A90 *= 60;
    }
    D_80074A58 = 1;
    D_80074A5C = 1;
}

static inline void Ask(u8 *text, s32 kind, s32 kind2, s32 sel, s32 on, u8 *yes, u8 *no) {
    D_80074A84 = kind;
    D_80074A8C = kind2;
    D_80074A98 = sel;
    D_80074A9C = 2;
    D_80074AA1 = on;
    D_80078538 = yes;
    D_80078540 = no;
    sprintf(D_80074AA4, text, D_80074A60 + 1, D_80074A60 + 1);
    D_80078534 = D_80074AA4;
    D_80074A58 = 2;
    D_80074A5C = 2;
}

void save_read_card_file(void) {
    u8 *buf;
    u8 *a;
    u8 *b;
    u8 *c;

    buf = sys_alloc_memory((D_80074A78 + 0x7F) & ~0x7F);
    switch (save_read_card_data(D_80074A68, D_80074A60, buf, D_80074A74, D_80074A78)) {
    case 0:
        if (D_80074CEC != 0 || D_80074CED != 0) {
            sys_copy_memory(D_80074A70, buf, D_80074A78);
            save_build_slot_labels();
        } else if (D_80074CAC != 0 && !D_80074CAC(buf)) {
            Show(text_get_string(0x101), 11, -1);
        } else {
            sys_copy_memory(D_80074A70, buf, D_80074A78);
            D_80074A7C = 1;
            Show(text_get_string(0x104), 4, 2);
        }
        break;
    case 1:
        if (D_80074CED != 0) {
            if (D_80074A7D != 0) {
                Show(text_get_string(0x10B), 18, -1);
            } else {
                Show(text_get_string(0x10C), 18, -1);
            }
        } else {
            if (D_80074A7D != 0) {
                Show(text_get_string(0x10B), 11, -1);
            } else {
                Show(text_get_string(0x10C), 11, -1);
            }
        }
        break;
    case 3:
    default:
    case 5:
    case 6:
    case 7:
    case 0x8000:
        if (D_80074CED != 0) {
            if (save_count_free_blocks(D_80074A60) <= 0) {
                Show(text_get_string(0x111), 18, -1);
            } else {
                sys_fill_memory(D_80074A70, 0, D_80074A78);
                save_build_slot_labels();
            }
        } else {
            Show(D_80074CFC, 11, -1);
        }
        break;
    case 4:
        if (D_80074CED != 0) {
            sys_fill_memory(D_80074A70, 0, D_80074A78);
            save_build_slot_labels();
        } else {
            a = text_get_string(0x10E);
            sprintf(D_80054B6C, D_8005AE38, a, text_get_string(0x10F));
            b = text_get_string(0x114);
            c = text_get_string(0x115);
            Ask(D_80054B6C, 5, 11, 0, 1, b, c);
        }
        break;
    case 2:
        Show(text_get_string(0x101), 11, -1);
        break;
    }
    sys_free_memory(buf);
}
