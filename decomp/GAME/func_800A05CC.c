/* pad_load_button_layout - Loads a player's button layout and stick calibration, or a standard layout if the controller plugged in is not the kind they set up. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 type; u32 flags; s32 min[4]; s32 max[4]; s32 z[4]; u16 k[7]; } Pad;
extern u16 D_800D704C;
extern u16 D_800D704E;
extern u16 D_800D7050;
extern u16 D_800D7052;
extern u16 D_800D7054;
extern u16 D_800D7056;
extern u16 D_800D7058;
extern u16 D_800D705A;
extern u16 D_800D705C;
extern u8 D_800D705E;
extern u8 D_800D705F;
extern u8 D_800D7060;
void *pad_get_settings(void);
s32 pad_get_type(s32);
void pad_set_axis_calibration(s32, s32, s32, s32, s32);

void pad_load_button_layout(s32 arg0) {
    Pad *p;
    s32 t, i;

    p = pad_get_settings();
    t = pad_get_type(arg0);
    D_800D704C = 0x80;
    D_800D704E = 0x20;
    if (t == p->type) {
        D_800D7050 = p->k[0];
        D_800D7052 = p->k[1];
        D_800D7054 = p->k[2];
        D_800D7056 = p->k[3];
        D_800D7058 = p->k[4];
        D_800D705A = p->k[5];
        D_800D705C = p->k[6];
        D_800D705E = (p->flags >> 2) & 1;
        D_800D705F = (p->flags >> 1) & 1;
        D_800D7060 = p->flags & 1;
        for (i = 0; i < 4; i++) {
            pad_set_axis_calibration(arg0, i, p->min[i], p->max[i], p->z[i]);
        }
    } else if (t == 4) {
        D_800D7050 = 0x4000;
        D_800D7052 = 0x8000;
        D_800D7054 = 0x2000;
        D_800D7056 = 0x40;
        D_800D7058 = 0x10;
        D_800D705A = 0x1000;
        D_800D705C = 0x800;
        D_800D705E = 1;
        D_800D705F = 1;
        D_800D7060 = 1;
        for (i = 0; i < 4; i++) {
            pad_set_axis_calibration(arg0, i, 0, 0xFFFF0000, 0x10000);
        }
    } else {
        D_800D7050 = 0x4000;
        D_800D7052 = 0x8000;
        D_800D7054 = 0x2000;
        D_800D7056 = 0x800;
        D_800D7058 = 0x400;
        D_800D705A = 0x1000;
        D_800D705C = 0x200;
        D_800D705E = 1;
        D_800D705F = 0;
        D_800D7060 = 0;
        for (i = 0; i < 4; i++) {
            pad_set_axis_calibration(arg0, i, 0, 0xFFFF0000, 0x10000);
        }
    }
}
