/* menu_select_controller - Picks the controller to set up and loads its saved settings, or fills in standard ones if a different kind of controller is now plugged in. */
typedef signed char s8; typedef unsigned char u8; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct {
    s32 mode;
    u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; u32 b6 : 26;
    s32 val[4]; s32 lo[4]; s32 hi[4];
    u16 key[8];
} Cfg;
typedef struct { u8 pad0[7]; s8 pad; } Arg;
extern s32 D_80090980;
extern u8 D_80090984[];
extern s32 D_80090A84;
extern Cfg *D_8009A424;
extern Cfg D_8009A428;
Cfg *pad_get_settings(s32);
void sprintf();
u8 pad_can_vibrate(s32);
s32 pad_get_type(s32);
u8 *text_get_string(s32);
void menu_set_active_pad(s32);

void menu_select_controller(Arg *arg0) {
    s32 i;

    D_80090980 = arg0->pad;
    menu_set_active_pad(D_80090980);
    sprintf(D_80090984, text_get_string(0x64), D_80090980 + 1);
    D_80090A84 = pad_get_type(D_80090980);
    D_8009A424 = pad_get_settings(D_80090980);
    if (D_80090A84 == D_8009A424->mode) {
        D_8009A428 = *D_8009A424;
    } else {
        D_8009A428.mode = D_80090A84;
        for (i = 0; i < 4; i++) {
            D_8009A428.val[i] = 0;
            D_8009A428.lo[i] = 0xFFFF0000;
            D_8009A428.hi[i] = 0x10000;
        }
        D_8009A428.b3 = D_8009A424->b3;
        D_8009A428.b5 = D_8009A424->b5;
        if (D_80090A84 == 4) {
            D_8009A428.b2 = 1;
            D_8009A428.b0 = 1;
            D_8009A428.b1 = 1;
            D_8009A428.b4 = 1;
        } else if (D_80090A84 == 2) {
            D_8009A428.b2 = 1;
            D_8009A428.b0 = 0;
            D_8009A428.b1 = 0;
            D_8009A428.b4 = 1;
        } else {
            D_8009A428.b2 = 0;
            D_8009A428.b0 = 0;
            D_8009A428.b1 = 0;
            D_8009A428.b4 = 0;
        }
        if (D_80090A84 == 4) {
            D_8009A428.key[0] = 0x4000;
            D_8009A428.key[1] = 0x8000;
            D_8009A428.key[2] = 0x2000;
            D_8009A428.key[3] = 0x40;
            D_8009A428.key[4] = 0x10;
            D_8009A428.key[5] = 0x1000;
            D_8009A428.key[6] = 0x800;
        } else {
            D_8009A428.key[0] = 0x4000;
            D_8009A428.key[1] = 0x8000;
            D_8009A428.key[2] = 0x2000;
            D_8009A428.key[3] = 0x800;
            D_8009A428.key[4] = 0x400;
            D_8009A428.key[5] = 0x1000;
            D_8009A428.key[6] = 0x200;
        }
        if (pad_can_vibrate(D_80090980)) {
            D_8009A428.b3 = 1;
        } else {
            D_8009A428.b3 = 0;
        }
    }
}
