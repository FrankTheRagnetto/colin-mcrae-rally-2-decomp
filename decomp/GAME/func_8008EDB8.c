/* hud_queue_pace_note - Puts a new pace note in the co-driver's list of up to five, splitting a bend that has a warning into two pictures, the bend and the warning. */
typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { u32 a, b; u8 time; u8 used : 1; u8 b9 : 1; u8 pad[2]; } Slot;
typedef struct { u32 a, b; u32 time : 8; u32 used : 1; u32 b9 : 1; u32 r : 22; } SlotW;
typedef union { u32 w; struct { u32 num : 4; u32 sev : 2; u32 p6 : 11; u32 dir : 4; u32 grp : 2; u32 p23 : 9; } f; } Word;
extern Word *D_800D6EDC;
extern SlotW D_800DB228[][5];
u8 car_is_codriver_silenced(s32);
u8 hud_pick_pace_note_picture(u32, s32 *, s32 *, s32 *, s32 *);

void hud_queue_pace_note(s32 arg0, u8 arg1, u8 arg2) {
    s32 sp18[2];
    s32 sp20[2];
    s32 sp28;
    s32 sp2C;
    u32 a, b;
    s32 i;
    u32 t;
    u32 sev, dir, grp, num;
    u8 f, g;

    b = 0;
    sp28 = 0;
    if (car_is_codriver_silenced(arg0)) return;
    if (arg1 != 0xFF) {
        a = D_800D6EDC[arg1].w;
        if (arg2 != 0xFF) b = D_800D6EDC[arg2].w;
        num = D_800D6EDC[arg1].f.num;
        sev = D_800D6EDC[arg1].f.sev;
        dir = D_800D6EDC[arg1].f.dir;
        grp = D_800D6EDC[arg1].f.grp;
        f = 0;
        if ((dir == 14 || dir == 2 || dir == 1) && sev != 0) f = 1;
        g = grp != 0 && sev != 0;
        if (b == 0) {
            if (f) {
                a -= dir << 17; b = dir << 17;
            } else if (g) {
                a -= grp << 21; b = grp << 21;
            }
        }
    } else {
        a = 0;
    }
    if (num == 6 && sev == 0 && dir == 0) return;
    for (i = 0; i < 5; i++) {
        if (!D_800DB228[arg0][i].used) {
            D_800DB228[arg0][i].used = 1;
            D_800DB228[arg0][i].b9 = 0;
            D_800DB228[arg0][i].time = 0x32;
            D_800DB228[arg0][i].a = a;
            if (b != 0) {
                D_800DB228[arg0][i].b = b;
                if (hud_pick_pace_note_picture(D_800DB228[arg0][i].b, &sp28, sp18, &sp2C, sp20)) {
                    D_800DB228[arg0][i].time = 0x32;
                }
            } else {
                D_800DB228[arg0][i].b = 0;
            }
            i = 5;
        }
    }
}
