/* menu_move_profile_cursor - Moves the cursor in the list of saved profiles, three rows by five columns for each of the two memory cards, jumping over empty places and missing cards. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 *text; s32 id : 16; u32 f0 : 1; u32 on : 1; s16 kind; u8 n; u8 sel; s32 pad[2]; } Item;
typedef struct Menu { u8 *name; s16 id; s8 n, sel; struct Menu *parent; u32 low : 25; u32 pos : 7; Item it[1]; } Menu;
extern s32 D_8009AF6C, D_8009AF70;
void menu_play_sound(s32);
s32 menu_get_step_buttons(void);
void save_poll_memory_cards(void);
s32 save_get_card_profile_count(s32);
s32 save_get_card_state(s32);
#define CUR m->it[m->sel].sel
#define SYNC m->it[2].sel = m->it[1].sel = m->it[0].sel = CUR; m->pos = CUR
#define ALL(v) m->sel = 0; m->it[0].sel = v; m->it[1].sel = v; m->it[2].sel = v
#define CELL (m->sel * n + CUR % n)
#define NONE0 (st0 == 4 || save_get_card_profile_count(0) == 0)
#define NONE1 (st1 == 4 || save_get_card_profile_count(1) == 0)
#define BACK idx = CELL; \
    while (m->sel != 0 && idx >= save_get_card_profile_count(1)) { m->sel--; idx = CELL; } \
    if (idx >= save_get_card_profile_count(1)) { CUR = save_get_card_profile_count(1) % n + 5; SYNC; }

void menu_move_profile_cursor(Menu *m) {
    s32 in, st0, st1, idx, page, n;
    u8 ok;

    n = 5;
    ok = 1;
    in = menu_get_step_buttons();
    idx = CELL;
    save_poll_memory_cards();
    st0 = save_get_card_state(0);
    st1 = save_get_card_state(1);
    if (m->sel < 3) {
        if (NONE0 && NONE1) {
            m->sel = 3;
        } else {
            if (NONE0) {
                if (CUR < 5) {
                    if (in & 0x80) { CUR = 5; SYNC; }
                    else { ALL(5); }
                }
            }
            if (NONE1) {
                if (CUR >= 5) {
                    if (in & 0x20) {
                        CUR = 4;
                        SYNC;
                        while (idx >= save_get_card_profile_count(0)) {
                            CUR--;
                            SYNC;
                            idx = CELL;
                        }
                    } else { ALL(0); }
                }
            }
            page = CUR / n;
            idx = CELL;
            if (idx >= save_get_card_profile_count(page)) {
                if (((in & 0x40) && m->sel == 0) || (in & 0x10)) {
                    if (NONE0) { ALL(n); }
                    else { ALL(0); }
                } else if (in & 0x40) {
                    m->sel = 3;
                } else if (page == 0) {
                    if ((in & 0x80) && CUR == 4) {
                        m->sel = save_get_card_profile_count(0) / n;
                        CUR = save_get_card_profile_count(0) % n - 1;
                        SYNC;
                    } else if (in & 0x20) {
                        if (NONE1) {
                            CUR--;
                            SYNC;
                            ok = 0;
                         } else {
                            CUR = 5;
                            SYNC;
                            BACK
                        }
                    }
                } else if (in & 0x20) {
                    if (CUR == 5) {
                        CUR = 5;
                        SYNC;
                        BACK
                    } else {
                        CUR--;
                        SYNC;
                        ok = 0;
                     }
                } else if (in & 0x80) {
                    CUR = 5;
                    SYNC;
                    BACK
                }
            }
        }
    } else {
        CUR = 0;
        SYNC;
    }
    if ((D_8009AF6C != m->sel || D_8009AF70 != CUR) && ok) {
        D_8009AF6C = m->sel;
        D_8009AF70 = CUR;
        menu_play_sound(6);
    }
}
