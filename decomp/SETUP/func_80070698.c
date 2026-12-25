/* menu_map_start_zoom - Starts zooming the stage map in on the chosen stage or back out: it can be told which, or simply switches; a full zoom takes half a second. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
typedef struct { u8 pad0[0x18]; s32 unk18, unk1C, unk20, unk24; u8 pad28[0x18]; s32 unk40; u8 pad44[9]; u8 unk4D; u8 pad4E[2]; } Ent;
extern s8 D_8007C91C;
extern Ent D_8007C95C[];
#define ABS(x) ((x) < 0 ? -(x) : (x))

static inline void go(Ent *e, s32 v) {
    if (e->unk20 != v) {

        e->unk18 = e->unk20;
        e->unk1C = v;
        e->unk4D = 1;
        e->unk24 = ABS(math_mul_fixed(e->unk1C, 0x320000) - math_mul_fixed(e->unk18, 0x320000));
        e->unk40 = sys_get_clock_hundredths();
    }
}

void menu_map_start_zoom(u8 arg0, u8 arg1) {
    Ent *e;

    if (D_8007C91C != -1) {
        e = &D_8007C95C[D_8007C91C];
        if (arg0) {
            if (e->unk1C != 0x10000) {
                go(e, 0x10000);
            }
        } else if (arg1) {
            if (e->unk1C != 0) {
                go(e, 0);
            }
        } else if (e->unk1C == 0) {
            go(e, 0x10000);
        } else if (e->unk1C == 0x10000) {
            go(e, 0);
        }
    }
}
