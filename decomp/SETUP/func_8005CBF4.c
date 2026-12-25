/* save_write_card_file - Writes the saved game to the memory card. If the file is already there and nobody has agreed yet, it first asks; a card that is not formatted leads to the format question, other problems to a message. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
extern u8 D_80054B6C[];
extern u8 D_8005AE38[];
extern s32 D_80074A58;
extern s32 D_80074A5C;
extern s32 D_80074A60;
extern s32 D_80074A68;
extern s32 D_80074A6C;
extern s32 D_80074A70;
extern u16 D_80074A74;
extern u16 D_80074A78;
extern u8 D_80074A7C;
extern u8 D_80074A7D;
extern s32 D_80074A80;
extern s32 D_80074A84;
extern s32 D_80074A8C;
extern s32 D_80074A90;
extern s32 D_80074A94;
extern s32 D_80074A98;
extern s32 D_80074A9C;
extern u8 D_80074AA0;
extern u8 D_80074AA1;
extern u8 D_80074AA4[];
extern u8 *D_80078534;
extern u8 *D_80078538;
extern u8 *D_80078540;
void sprintf();
u8 *text_get_string(s32);
s32 save_write_card_data(s32, s32, s32, u16, u16, s32, s32);
s32 save_check_file_exists(s32, s32);

static inline void message(u8 *text, s32 icon, s32 time) {
    D_80074A80 = icon;
    D_80074A90 = time;
    D_80074A94 = 0;
    D_80078534 = D_80074AA4;
    sprintf(D_80074AA4, text, D_80074A60 + 1, D_80074A60 + 1);
    if (D_80074A90 > 0) D_80074A90 *= 60;
}

static inline void ask(u8 *yes, u8 *no, s32 icon, s32 icon2, s32 def, u8 *text) {
    D_80074A84 = icon;
    D_80074A8C = icon2;
    D_80074A98 = def;
    D_80074A9C = 2;
    D_80074AA1 = 1;
    D_80078538 = yes;
    D_80078540 = no;
    sprintf(D_80074AA4, text, D_80074A60 + 1, D_80074A60 + 1);
    D_80078534 = D_80074AA4;
}

static inline void state(s32 n) {
    D_80074A58 = n;
    D_80074A5C = n;
}

void save_write_card_file(void) {
    s32 r;
    u8 *a, *b;

    r = save_check_file_exists(D_80074A68, D_80074A60);
    if (r == 0 && D_80074AA0 == 0) {
        D_80074AA0 = 1;
        ask(text_get_string(0xFC), text_get_string(0xFD), 0xC, 0x12, 1, text_get_string(0x109));
        state(2);
        return;
    }
    if (r == 0 || r == 5) {
        r = save_write_card_data(D_80074A68, D_80074A60, D_80074A70, D_80074A74, D_80074A78, D_80074A6C, 0);
    }
    if (r == 4) goto c4;
    if (r < 5) {
        if (r == 1) goto c1;
        if (r < 2) {
            if (r == 0) goto c0;
        }
        goto def;
    }
    if (r == 7) goto c7;
    goto def;
c0:
    D_80074A7C = 1;
    message(text_get_string(0x10A), 4, 2);
    state(1);
    return;
c1:
    if (D_80074A7D != 0) {
        message(text_get_string(0x10B), 0x12, -1);
        state(1);
    } else {
        message(text_get_string(0x10C), 0x12, -1);
        state(1);
    }
    
    return;
def:
    message(text_get_string(0x106), 0x12, -1);
    D_80074A58 = 1;
    D_80074A5C = 1;
    return;
c7:
    message(text_get_string(0x111), 0x12, -1);
    D_80074A58 = 1;
    D_80074A5C = 1;
    return;
c4:
    a = text_get_string(0x10E);
    sprintf(D_80054B6C, D_8005AE38, a, text_get_string(0x110));
    ask(text_get_string(0xFC), text_get_string(0xFD), 0x27, 0x12, 1, D_80054B6C);
    state(2);
}
