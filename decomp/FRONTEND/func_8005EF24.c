/* save_update_card_dialog - Runs the whole memory card conversation one step at a time: messages, questions, card slot choice, loading, saving, formatting, and noticing when the card is pulled out. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u32 b0:4; u32 up:1; u32 b5:1; u32 down:1; u32 b7:7; u32 ok:1; u32 b15:17; } Btn;
typedef struct { u8 pad0[8]; Btn btn; } Pad;
extern u8 D_80054B6C[];
extern s32 D_8005AD68;
extern s32 D_8005AD74;
extern u8 D_8005AEAC[];
extern u8 D_8005AEC4[];
extern u8 D_8005AECC[];
extern u8 D_8005AED8[];
extern s32 D_80090AAC;
extern s32 D_80090AB0;
extern u32 D_80090AB4;
extern s32 D_80090AB8;
extern s32 D_80090AC4;
extern s32 D_80090AC8;
extern s32 D_80090ACC;
extern u8 D_80090AD0;
extern u8 D_80090AD1;
extern u8 D_80090AD2;
extern u8 D_80090AD3;
extern s32 D_80090AD4;
extern s32 D_80090AD8;
extern s32 D_80090ADC;
extern s32 D_80090AE0;
extern s32 D_80090AE4;
extern s32 D_80090AE8;
extern s32 D_80090AEC;
extern s32 D_80090AF0;
extern u8 D_80090AF4;
extern u8 D_80090AF5;
extern u8 D_80090AF8[];
extern u8 D_80090BF8[];
extern u8 D_80090C78[];
extern u8 D_80090D04[];
extern s32 D_80090D24;
extern s32 D_80090D28;
extern s32 D_80090D2C;
extern u8 D_80090D30;
extern u8 D_80090D31;
extern u8 D_80090D40;
extern u8 D_80090D41;
extern s32 D_80090D44;
extern s32 D_80090D48;
extern u8 D_80090D4C;
extern s32 D_80090D78;
extern u8 D_8009A470[];
extern u8 *D_8009A570;
extern u8 *D_8009A574;
extern u8 *D_8009A578;
extern u8 *D_8009A57C;
extern s32 D_8009A780[];
void sys_copy_memory(s32, s32, s32);
void sprintf();
void sys_free_memory(s32);
Pad *pad_get_state(s32);
u8 *text_get_string(s32);
s32 save_probe_card(s32);
void menu_play_sound_id(s32);
void save_read_file(void);
void save_write_file(void);
void save_update_profile_file(void);
void save_read_profile_file(void);
void save_format_card(s32, s32);

static inline void wait(u8 *msg, s32 next, s32 secs) {
    D_80090AD4 = next;
    D_80090AE4 = secs;
    D_80090AE8 = 0;
    D_8009A570 = D_80090AF8;
    sprintf(D_80090AF8, msg, D_80090AB4 + 1, D_80090AB4 + 1);
    if (D_80090AE4 > 0) {
        D_80090AE4 *= 60;
    }
    D_80090AAC = 1;
    D_80090AB0 = 1;
}

static inline void ask2(u8 *a, u8 *c, u8 *msg, s32 n0, s32 n2, s32 sel, s32 flag) {
    D_80090AD8 = n0;
    D_80090AE0 = n2;
    D_80090AEC = sel;
    D_80090AF0 = 2;
    D_80090AF5 = flag;
    D_8009A574 = a;
    D_8009A57C = c;
    sprintf(D_80090AF8, msg, D_80090AB4 + 1, D_80090AB4 + 1);
    D_8009A570 = D_80090AF8;
    D_80090AAC = 2;
    D_80090AB0 = 2;
}

static inline void ask3(u8 *a, u8 *b, u8 *c, u8 *msg, s32 n0, s32 n1, s32 n2, s32 flag) {
    D_80090AD8 = n0;
    D_80090ADC = n1;
    D_80090AE0 = n2;
    D_80090AEC = 0;
    D_80090AF0 = 3;
    D_80090AF5 = flag;
    D_8009A574 = a;
    D_8009A578 = b;
    D_8009A57C = c;
    sprintf(D_80090AF8, msg, D_80090AB4 + 1, D_80090AB4 + 1);
    D_8009A570 = D_80090AF8;
    D_80090AAC = 3;
    D_80090AB0 = 3;
}

static inline void check(s32 text, s32 next) {
    D_80090AD1 = save_probe_card(D_80090AB4) != 1;
    sprintf(D_80054B6C, D_8005AEC4, text_get_string(text), text_get_string(0x107));
    wait(D_80054B6C, next, 1);
}

s32 save_update_card_dialog(void) {
    Btn btn = pad_get_state(D_80090AB8)->btn;
    u8 ok = btn.ok;
    u8 up = btn.up;
    u8 down = btn.down;

    switch (D_80090AAC) {
    case 0:
        break;
    case 1:
        if (D_80090AE4 == -1) {
            if (ok) {
                D_80090AAC = D_80090AD4;
            }
        } else {
            D_80090AE8++;
            if (D_80090AE8 < 20 || !ok) {
                D_80090AE4--;
                if (D_80090AE4 > 0) {
                    break;
                }
            }
            D_80090AAC = D_80090AD4;
        }
        break;
    case 42:
        D_80090AD8 = 42;
        D_80090ADC = 42;
        if (D_80090D41) {
            D_80090AE0 = 18;
            D_80090AB0 = 18;
        } else {
            D_80090AE0 = 11;
            D_80090AB0 = 11;
        }
        D_80090AEC = 0;
        D_80090AF0 = 5;
        D_80090AF5 = 1;
        D_8009A574 = 0;
        D_8009A578 = 0;
        D_8009A57C = 0;
        D_8009A570 = 0;
        D_80090AAC = 41;
        D_80090AB0 = 41;
        break;
    case 2:
    case 3:
    case 41:
        if (up) {
            D_80090AEC--;
            if (D_80090AEC < 0) {
                D_80090AEC = 0;
            }
            menu_play_sound_id(D_8005AD74);
        } else if (down) {
            D_80090AEC++;
            if (D_80090AEC >= D_80090AF0) {
                D_80090AEC = D_80090AF0 - 1;
            }
            menu_play_sound_id(D_8005AD74);
        }
        if (D_80090AF5 && D_80090AB4 < 2) {
            D_80090D78++;
            if (D_80090D78 % 10 == 0 && save_probe_card(D_80090AB4) == 1) {
                if (D_80090D30) {
                    wait(text_get_string(0xF9), 20, -1);
                } else if (D_80090D31) {
                    wait(text_get_string(0xF9), 31, -1);
                } else {
                    wait(text_get_string(0xF9), D_80090AE0, -1);
                }
                break;
            }
        }
        if (ok) {
            menu_play_sound_id(D_8005AD68);
            if (D_80090AAC == 2) {
                if (D_80090AEC == 0) {
                    D_80090AAC = D_80090AD8;
                } else {
                    D_80090AAC = D_80090AE0;
                }
            } else if (D_80090AAC == 3) {
                if (D_80090AEC == 0) {
                    D_80090AAC = D_80090AD8;
                } else if (D_80090AEC == 1) {
                    D_80090AAC = D_80090ADC;
                } else {
                    D_80090AAC = D_80090AE0;
                }
            } else if (D_80090AAC == 41) {
                if (D_80090AEC >= D_80090AF0 - 1) {
                    D_80090AAC = D_80090AE0;
                } else if (D_80090D40) {
                    if (D_8009A780[D_80090AEC] != 0) {
                        sys_copy_memory(D_80090D44, D_8009A780[D_80090AEC], D_80090D48);
                        wait(text_get_string(0xF2), 4, 2);
                        D_80090AD0 = 1;
                    }
                } else if (D_80090D41) {
                    D_80090AC8 = D_80090AEC * 0x780;
                    D_80090AC4 = D_80090D44;
                    D_80090ACC = D_80090D48;
                    if (D_8009A780[D_80090AEC] != 0) {
                        ask2(text_get_string(5), text_get_string(4), text_get_string(0xF7), 12, 42, 1, 1);
                    } else {
                        D_80090AAC = 12;
                        D_80090AB0 = 12;
                    }
                }
            }
        }
        break;
    case 4:
        if ((D_80090D40 || D_80090D41) && D_80090AC4 != 0 && D_80090D4C) {
            sys_free_memory(D_80090AC4);
        }
        D_80090AAC = 0;
        break;
    case 5:
        if (D_80090AB4 >= 2) {
            sprintf(D_80090BF8, text_get_string(0xED), 1);
            sprintf(D_80090C78, text_get_string(0xED), 2);
            if (D_80090D41) {
                ask3(D_80090BF8, D_80090C78, text_get_string(0x103), text_get_string(0x109), 6, 7, 18, 0);
            } else if (D_80090D40) {
                ask3(D_80090BF8, D_80090C78, text_get_string(0x103), text_get_string(0x108), 6, 7, 11, 0);
            } else {
                ask3(D_80090BF8, D_80090C78, text_get_string(0x103), text_get_string(0x108), 6, 7, 11, 0);
            }
        } else {
            check(0xF1, 8);
        }
        break;
    case 6:
        D_80090AB4 = 0;
        check(0xF1, 8);
        break;
    case 7:
        D_80090AB4 = 1;
        check(0xF1, 8);
        break;
    case 8:
        save_read_file();
        break;
    case 9:
        wait(text_get_string(0xF2), 4, 2);
        break;
    case 10:
        wait(text_get_string(0xEF), 4, 2);
        break;
    case 11:
        wait(text_get_string(0xF0), 4, 2);
        break;
    case 12:
        if (D_80090AB4 >= 2) {
            sprintf(D_80090BF8, text_get_string(0xED), 1);
            sprintf(D_80090C78, text_get_string(0xED), 2);
            ask3(D_80090BF8, D_80090C78, text_get_string(0x103), text_get_string(0x109), 13, 14, 18, 0);
        } else {
            check(0xF6, 15);
        }
        break;
    case 13:
        D_80090AB4 = 0;
        check(0xF6, 15);
        break;
    case 14:
        D_80090AB4 = 1;
        check(0xF6, 15);
        break;
    case 15:
        save_write_file();
        break;
    case 16:
        wait(text_get_string(0xF8), 4, 2);
        break;
    case 17:
        wait(text_get_string(0xF4), 4, 2);
        break;
    case 18:
        D_80090AF4 = 0;
        if (D_80090AD3 && D_80090AB4 < 2) {
            if (D_80090AD2) {
                D_80090AB4 = -1;
            }
            sprintf(D_80054B6C, D_8005AEAC, text_get_string(0xF5), text_get_string(0x10B));
            ask2(text_get_string(5), text_get_string(4), D_80054B6C, 12, 19, 0, 0);
        } else {
            wait(text_get_string(0xF5), 4, 2);
        }
        break;
    case 19:
        D_80090AF4 = 0;
        wait(text_get_string(0xF5), 4, 2);
        break;
    case 30:
        sprintf(D_80054B6C, D_8005AECC, text_get_string(0x112), text_get_string(0x186), text_get_string(0x115));
        ask2(text_get_string(5), text_get_string(4), D_80054B6C, 12, 28, 0, 1);
        break;
    case 21:
        sprintf(D_8009A470, D_8005AED8, text_get_string(0x113), text_get_string(0x185), text_get_string(0x116));
        sprintf(D_80054B6C, D_8009A470, D_80090D04, D_80090D2C, D_80090D28, D_80090D24);
        ask2(text_get_string(5), text_get_string(4), D_80054B6C, 22, 28, 0, 1);
        break;
    case 20:
        sprintf(D_80090BF8, text_get_string(0xED), 1);
        sprintf(D_80090C78, text_get_string(0xED), 2);
        sprintf(D_80054B6C, text_get_string(0x117), D_80090D04);
        ask3(D_80090BF8, D_80090C78, text_get_string(0x103), D_80054B6C, 23, 24, 29, 0);
        break;
    case 22:
        if (D_80090AB4 >= 2) {
            D_80090AB4 = 0;
        }
        check(0x118, 25);
        break;
    case 23:
        D_80090AB4 = 0;
        check(0x118, 25);
        break;
    case 24:
        D_80090AB4 = 1;
        check(0x118, 25);
        break;
    case 25:
        save_update_profile_file();
        break;
    case 28:
    case 29:
        D_80090AF4 = 0;
        wait(text_get_string(0x10F), 4, 2);
        break;
    case 31:
        sprintf(D_80090BF8, text_get_string(0xED), 1);
        sprintf(D_80090C78, text_get_string(0xED), 2);
        sprintf(D_80054B6C, text_get_string(0x117), D_80090D04);
        ask3(D_80090BF8, D_80090C78, text_get_string(0x103), D_80054B6C, 32, 33, 38, 0);
        break;
    case 32:
        D_80090AB4 = 0;
        check(0xF1, 34);
        break;
    case 33:
        D_80090AB4 = 1;
        check(0xF1, 34);
        break;
    case 34:
        save_read_profile_file();
        break;
    case 37:
    case 38:
        D_80090AF4 = 0;
        wait(text_get_string(0xF0), 4, 2);
        break;
    case 39:
        check(0x104, 40);
        break;
    case 40:
        save_format_card(12, 18);
        break;
    }
    if (D_80090AAC == 0) {
        D_80090AF4 = 0;
        return 1;
    }
    return 0;
}
