/* save_update_service_card_dialog - Runs the memory card window one step at a time: reads up, down and confirm, moves the choice, and goes from choosing a card to reading, choosing a slot, agreeing to overwrite, writing, formatting or giving up. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s32 pad0[2]; u32 btn; } Pad;
extern u8 D_80054B6C[];
extern s32 D_8005AD68;
extern s32 D_8005AD74;
extern u8 D_8005AE38[];
extern u8 D_8005AE50[];
extern u8 D_8005AE58[];
extern u8 D_8005AE64[];
extern s32 D_80074A58;
extern s32 D_80074A5C;
extern u32 D_80074A60;
extern s32 D_80074A64;
extern s32 D_80074A70;
extern s32 D_80074A74;
extern s32 D_80074A78;
extern u8 D_80074A7C;
extern u8 D_80074A7D;
extern u8 D_80074A7E;
extern u8 D_80074A7F;
extern s32 D_80074A80;
extern s32 D_80074A84;
extern s32 D_80074A88;
extern s32 D_80074A8C;
extern s32 D_80074A90;
extern s32 D_80074A94;
extern s32 D_80074A98;
extern s32 D_80074A9C;
extern u8 D_80074AA0;
extern u8 D_80074AA1;
extern u8 D_80074AA4[];
extern u8 D_80074BA4[];
extern u8 D_80074C24[];
extern u8 D_80074CB0[];
extern s32 D_80074CD0;
extern s32 D_80074CD4;
extern s32 D_80074CD8;
extern u8 D_80074CDC;
extern u8 D_80074CDD;
extern u8 D_80074CEC;
extern u8 D_80074CED;
extern s32 D_80074CF0;
extern s32 D_80074CF4;
extern u8 D_80074CF8;
extern s32 D_80074D24;
extern u8 D_80078434[];
extern u8 *D_80078534;
extern u8 *D_80078538;
extern u8 *D_8007853C;
extern u8 *D_80078540;
extern s32 D_80078744[];
Pad *pad_get_state(s32);
void menu_play_sound_id(s32);
s32 save_probe_card(u32);
u8 *text_get_string(s32);
void sprintf();
void sys_copy_memory(s32, s32, s32);
void sys_free_memory(s32);
void save_read_card_file(void);
void save_write_card_file(void);
void save_rewrite_existing_file(void);
void save_reload_existing_file(void);
void save_format_card_in_service(s32, s32);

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

static inline void Ask3(u8 *text, s32 kind, s32 kind1, s32 kind2, s32 sel, s32 on, u8 *a, u8 *b, u8 *c) {
    D_80074A84 = kind;
    D_80074A88 = kind1;
    D_80074A8C = kind2;
    D_80074A98 = sel;
    D_80074A9C = 3;
    D_80074AA1 = on;
    D_80078538 = a;
    D_8007853C = b;
    D_80078540 = c;
    sprintf(D_80074AA4, text, D_80074A60 + 1, D_80074A60 + 1);
    D_80078534 = D_80074AA4;
    D_80074A58 = 3;
    D_80074A5C = 3;
}

u8 save_update_service_card_dialog(void) {
    Pad *pad = pad_get_state(D_80074A64);
    u8 ok = (pad->btn >> 14) & 1;
    u8 up = (pad->btn >> 4) & 1;
    u8 down = (pad->btn >> 6) & 1;

    switch (D_80074A58) {
    case 0:
        break;
    case 1:
        if (D_80074A90 == -1) {
            if (!ok) break;
        } else {
            D_80074A94++;
            if (D_80074A94 < 20 || !ok) {
                D_80074A90--;
                if (D_80074A90 > 0) break;
            }
        }
        D_80074A58 = D_80074A80;
        break;
    case 42:
        D_80074A84 = 42;
        D_80074A88 = 42;
        if (D_80074CED) {
            D_80074A5C = D_80074A8C = 18;
        } else {
            D_80074A5C = D_80074A8C = 11;
        }
        D_80074A98 = 0;
        D_80074A9C = 5;
        D_80074AA1 = 1;
        D_80078538 = 0;
        D_8007853C = 0;
        D_80078540 = 0;
        D_80078534 = 0;
        D_80074A58 = 41;
        D_80074A5C = 41;
        break;
    case 2:
    case 3:
    case 41: {
        u8 *a1;
        u8 *b1;

        if (up) {
            D_80074A98--;
            if (D_80074A98 < 0) {
                D_80074A98 = 0;
            }
            menu_play_sound_id(D_8005AD74);
        } else if (down) {
            D_80074A98++;
            if (D_80074A98 >= D_80074A9C) {
                D_80074A98 = D_80074A9C - 1;
            }
            menu_play_sound_id(D_8005AD74);
        }
        if (D_80074AA1 && D_80074A60 < 2) {
            D_80074D24++;
            if (D_80074D24 % 10 == 0 && save_probe_card(D_80074A60) == 1) {
                if (D_80074CDC) {
                    Show(text_get_string(0x10B), 20, -1);
                } else if (D_80074CDD) {
                    Show(text_get_string(0x10B), 31, -1);
                } else {
                    Show(text_get_string(0x10B), D_80074A8C, -1);
                }
                break;
            }
        }
        if (ok) {
            menu_play_sound_id(D_8005AD68);
            if (D_80074A58 == 2) {
                if (D_80074A98 == 0) {
                    D_80074A58 = D_80074A84;
                } else {
                    D_80074A58 = D_80074A8C;
                }
            } else if (D_80074A58 == 3) {
                if (D_80074A98 == 0) {
                    D_80074A58 = D_80074A84;
                } else if (D_80074A98 == 1) {
                    D_80074A58 = D_80074A88;
                } else {
                    D_80074A58 = D_80074A8C;
                }
            } else if (D_80074A58 == 41) {
                if (D_80074A98 >= D_80074A9C - 1) {
                    D_80074A58 = D_80074A8C;
                } else if (D_80074CEC) {
                    if (D_80078744[D_80074A98]) {
                        sys_copy_memory(D_80074CF0, D_80078744[D_80074A98], D_80074CF4);
                        Show(text_get_string(0x104), 4, 2);
                        D_80074A7C = 1;
                    }
                } else if (D_80074CED) {
                    D_80074A74 = D_80074A98 * 0x780;
                    D_80074A70 = D_80074CF0;
                    D_80074A78 = D_80074CF4;
                    if (D_80078744[D_80074A98]) {
                        a1 = text_get_string(0xFC);
                        b1 = text_get_string(0xFD);
                        Ask(text_get_string(0x109), 12, 42, 1, 1, a1, b1);
                    } else {
                        D_80074A58 = 12;
                        D_80074A5C = 12;
                    }
                }
            }
        }
        break;
    }
    case 4:
        if ((D_80074CEC || D_80074CED) && D_80074A70 && D_80074CF8) {
            sys_free_memory(D_80074A70);
        }
        D_80074A58 = 0;
        break;
    case 5: {
        u8 *c1;
        u8 *c2;
        u8 *c3;
        u8 *a1;

        if (D_80074A60 >= 2) {
            sprintf(D_80074BA4, text_get_string(0xFF), 1);
            sprintf(D_80074C24, text_get_string(0xFF), 2);
            if (D_80074CED) {
                c1 = text_get_string(0x115);
                Ask3(text_get_string(0x11B), 6, 7, 18, 0, 0, D_80074BA4, D_80074C24, c1);
            } else if (D_80074CEC) {
                c2 = text_get_string(0x115);
                Ask3(text_get_string(0x11A), 6, 7, 11, 0, 0, D_80074BA4, D_80074C24, c2);
            } else {
                c3 = text_get_string(0x115);
                Ask3(text_get_string(0x11A), 6, 7, 11, 0, 0, D_80074BA4, D_80074C24, c3);
            }
        } else {
            D_80074A7D = save_probe_card(D_80074A60) != 1;
            a1 = text_get_string(0x103);
            sprintf(D_80054B6C, D_8005AE50, a1, text_get_string(0x119));
            Show(D_80054B6C, 8, 1);
        }
        break;
    }
    case 6: {
        u8 *a1;

        D_80074A60 = 0;
        D_80074A7D = save_probe_card(D_80074A60) != 1;
        a1 = text_get_string(0x103);
        sprintf(D_80054B6C, D_8005AE50, a1, text_get_string(0x119));
        Show(D_80054B6C, 8, 1);
        break;
    }
    case 7: {
        u8 *a1;

        D_80074A60 = 1;
        D_80074A7D = save_probe_card(D_80074A60) != 1;
        a1 = text_get_string(0x103);
        sprintf(D_80054B6C, D_8005AE50, a1, text_get_string(0x119));
        Show(D_80054B6C, 8, 1);
        break;
    }
    case 8:
        save_read_card_file();
        break;
    case 9:
        Show(text_get_string(0x104), 4, 2);
        break;
    case 10:
        Show(text_get_string(0x101), 4, 2);
        break;
    case 11:
        Show(text_get_string(0x102), 4, 2);
        break;
    case 12: {
        u8 *c1;
        u8 *a1;

        if (D_80074A60 >= 2) {
            sprintf(D_80074BA4, text_get_string(0xFF), 1);
            sprintf(D_80074C24, text_get_string(0xFF), 2);
            c1 = text_get_string(0x115);
            Ask3(text_get_string(0x11B), 13, 14, 18, 0, 0, D_80074BA4, D_80074C24, c1);
        } else {
            D_80074A7D = save_probe_card(D_80074A60) != 1;
            a1 = text_get_string(0x108);
            sprintf(D_80054B6C, D_8005AE50, a1, text_get_string(0x119));
            Show(D_80054B6C, 15, 1);
        }
        break;
    }
    case 13: {
        u8 *a1;

        D_80074A60 = 0;
        D_80074A7D = save_probe_card(D_80074A60) != 1;
        a1 = text_get_string(0x108);
        sprintf(D_80054B6C, D_8005AE50, a1, text_get_string(0x119));
        Show(D_80054B6C, 15, 1);
        break;
    }
    case 14: {
        u8 *a1;

        D_80074A60 = 1;
        D_80074A7D = save_probe_card(D_80074A60) != 1;
        a1 = text_get_string(0x108);
        sprintf(D_80054B6C, D_8005AE50, a1, text_get_string(0x119));
        Show(D_80054B6C, 15, 1);
        break;
    }
    case 15:
        save_write_card_file();
        break;
    case 16:
        Show(text_get_string(0x10A), 4, 2);
        break;
    case 17:
        Show(text_get_string(0x106), 4, 2);
        break;
    case 18: {
        u8 *a1;
        u8 *a2;
        u8 *b1;

        D_80074AA0 = 0;
        if (D_80074A7F && D_80074A60 < 2) {
            if (D_80074A7E) {
                D_80074A60 = -1;
            }
            a1 = text_get_string(0x107);
            sprintf(D_80054B6C, D_8005AE38, a1, text_get_string(0x11D));
            a2 = text_get_string(0xFC);
            b1 = text_get_string(0xFD);
            Ask(D_80054B6C, 12, 19, 0, 0, a2, b1);
        } else {
            Show(text_get_string(0x107), 4, 2);
        }
        break;
    }
    case 19:
        D_80074AA0 = 0;
        Show(text_get_string(0x107), 4, 2);
        break;
    case 30: {
        u8 *a1;
        u8 *b1;
        u8 *a2;
        u8 *b2;

        a1 = text_get_string(0x124);
        b1 = text_get_string(0x137);
        sprintf(D_80054B6C, D_8005AE58, a1, b1, text_get_string(0x127));
        a2 = text_get_string(0xFC);
        b2 = text_get_string(0xFD);
        Ask(D_80054B6C, 12, 28, 0, 1, a2, b2);
        break;
    }
    case 21: {
        u8 *a1;
        u8 *b1;
        u8 *a2;
        u8 *b2;

        a1 = text_get_string(0x125);
        b1 = text_get_string(0x136);
        sprintf(D_80078434, D_8005AE64, a1, b1, text_get_string(0x128));
        sprintf(D_80054B6C, D_80078434, D_80074CB0, D_80074CD8, D_80074CD4, D_80074CD0);
        a2 = text_get_string(0xFC);
        b2 = text_get_string(0xFD);
        Ask(D_80054B6C, 22, 28, 0, 1, a2, b2);
        break;
    }
    case 20:
        sprintf(D_80074BA4, text_get_string(0xFF), 1);
        sprintf(D_80074C24, text_get_string(0xFF), 2);
        sprintf(D_80054B6C, text_get_string(0x129), D_80074CB0);
        Ask3(D_80054B6C, 23, 24, 29, 0, 0, D_80074BA4, D_80074C24, text_get_string(0x115));
        break;
    case 22: {
        u8 *a1;

        if (D_80074A60 >= 2) {
            D_80074A60 = 0;
        }
        D_80074A7D = save_probe_card(D_80074A60) != 1;
        a1 = text_get_string(0x12A);
        sprintf(D_80054B6C, D_8005AE50, a1, text_get_string(0x119));
        Show(D_80054B6C, 25, 1);
        break;
    }
    case 23: {
        u8 *a1;

        D_80074A60 = 0;
        D_80074A7D = save_probe_card(D_80074A60) != 1;
        a1 = text_get_string(0x12A);
        sprintf(D_80054B6C, D_8005AE50, a1, text_get_string(0x119));
        Show(D_80054B6C, 25, 1);
        break;
    }
    case 24: {
        u8 *a1;

        D_80074A60 = 1;
        D_80074A7D = save_probe_card(D_80074A60) != 1;
        a1 = text_get_string(0x12A);
        sprintf(D_80054B6C, D_8005AE50, a1, text_get_string(0x119));
        Show(D_80054B6C, 25, 1);
        break;
    }
    case 25:
        save_rewrite_existing_file();
        break;
    case 28:
    case 29:
        D_80074AA0 = 0;
        Show(text_get_string(0x121), 4, 2);
        break;
    case 31:
        sprintf(D_80074BA4, text_get_string(0xFF), 1);
        sprintf(D_80074C24, text_get_string(0xFF), 2);
        sprintf(D_80054B6C, text_get_string(0x129), D_80074CB0);
        Ask3(D_80054B6C, 32, 33, 38, 0, 0, D_80074BA4, D_80074C24, text_get_string(0x115));
        break;
    case 32: {
        u8 *a1;

        D_80074A60 = 0;
        D_80074A7D = save_probe_card(D_80074A60) != 1;
        a1 = text_get_string(0x103);
        sprintf(D_80054B6C, D_8005AE50, a1, text_get_string(0x119));
        Show(D_80054B6C, 34, 1);
        break;
    }
    case 33: {
        u8 *a1;

        D_80074A60 = 1;
        D_80074A7D = save_probe_card(D_80074A60) != 1;
        a1 = text_get_string(0x103);
        sprintf(D_80054B6C, D_8005AE50, a1, text_get_string(0x119));
        Show(D_80054B6C, 34, 1);
        break;
    }
    case 34:
        save_reload_existing_file();
        break;
    case 37:
    case 38:
        D_80074AA0 = 0;
        Show(text_get_string(0x102), 4, 2);
        break;
    case 39: {
        u8 *a1;

        D_80074A7D = save_probe_card(D_80074A60) != 1;
        a1 = text_get_string(0x116);
        sprintf(D_80054B6C, D_8005AE50, a1, text_get_string(0x119));
        Show(D_80054B6C, 40, 1);
        break;
    }
    case 40:
        save_format_card_in_service(12, 18);
        break;
    }
    if (D_80074A58 == 0) {
        D_80074AA0 = 0;
        return 1;
    }
    return 0;
}
