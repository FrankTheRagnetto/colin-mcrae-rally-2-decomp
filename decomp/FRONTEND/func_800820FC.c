/* menu_type_short_name - Handles a letter picked on the short name screen: adds it (three letters at most), deletes the last one, or confirms and moves on. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 x0; s16 type; u8 x6; u8 cur; s32 x8, xC, x10; } Row;
typedef struct { u8 p[7]; s8 row; u8 q[12]; Row r[3]; } Menu;
extern s8 D_80054B6C[];
extern s8 D_80098800[];
extern s8 D_8009880C[];
extern s8 D_80098818[];
s8 *race_get_player_driver_name(s32);
s32 strlen(s8 *);
s8 *strcpy(s8 *, s8 *);
void menu_request_page(s32);
void menu_play_sound(s32);
u8 menu_get_edited_player(void);
s32 menu_get_page_after_initials(void);

void menu_type_short_name(Menu *m) {
    s8 *t;
    s32 n;
    s32 c;

    strcpy(D_80054B6C, race_get_player_driver_name(menu_get_edited_player()));
    n = strlen(D_80054B6C);
    if (m->r[m->row].type == 2) {
        c = D_80098818[m->r[2].cur];
        if (c == '<') {
            if (D_80054B6C[0] != 0) {
                D_80054B6C[strlen(D_80054B6C) - 1] = 0;
                menu_play_sound(1);
            }
            goto end;
        }
        if (c == '_') {
            if (n > 0) {
                menu_request_page(menu_get_page_after_initials());
            }
            return;
        }
    }
    if (n < 3) {
        switch (m->r[m->row].type) {
        case 0:
            t = D_80098800;
            break;
        case 1:
            t = D_8009880C;
            break;
        case 2:
            t = D_80098818;
            break;
        }
        D_80054B6C[n] = t[m->r[m->row].cur];
        D_80054B6C[n + 1] = 0;
        if (n == 2) {
            m->row = 2;
            m->r[2].cur = 9;
        }
        menu_play_sound(0);
    } else {
        menu_play_sound(4);
    }
end:
    save_set_player_name(menu_get_edited_player(), D_80054B6C);
}
