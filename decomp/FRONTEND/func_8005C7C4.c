/* menu_capture_button_press - While an action waits for its new button, takes the one button pressed and assigns it; if another action already had that button, the two swap. Goes back if the controller was changed. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;
typedef struct { u8 pad[0x38]; u16 map[7]; } K;
typedef struct { u8 pad[8]; u16 unk8; } P;
extern s32 D_80090980;
extern s32 D_80090A84;
extern u8 D_80090A88;
extern u8 D_80090A89;
extern P *D_80090A8C;
extern K D_8009A3DC;
P *pad_get_state(s32);
s32 pad_get_type(s32);
void menu_set_allowed_controls(void *, u8, u8, u8, u8);
void menu_request_page(void *);
void *menu_get_controller_choice_page(void);

void menu_capture_button_press(void *arg0) {
    s32 mask = 0xFF56;
    s32 i, n;
    u16 v, old;
    P *p;

    if (pad_get_type(D_80090980) == 4) {
        mask = 0x3C50;
    }
    if (pad_get_type(D_80090980) != D_80090A84) {
        menu_request_page(menu_get_controller_choice_page());
    }
    if (D_80090A88 != 0) {
        v = pad_get_state(D_80090980)->unk8;
        if (v & mask) {
            n = 0;
            for (i = 0; i < 16; i++) {
                if ((v >> i) & 1) {
                    n++;
                }
            }
            if (n == 1) {
                old = D_8009A3DC.map[D_80090A89];
                D_8009A3DC.map[D_80090A89] = v;
                for (i = 0; i < 7; i++) {
                    if (i != D_80090A89 && D_8009A3DC.map[i] == v) {
                        D_8009A3DC.map[i] = old;
                        break;
                    }
                }
                p = D_80090A8C;
                D_80090A88 = 0;
                D_80090A89 = 0;
                D_80090A8C = 0;
                p->unk8 = 8;
                menu_set_allowed_controls(arg0, 1, 1, 1, 1);
            }
        }
    }
}
