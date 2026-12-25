/* input_check_pause_request - Tells whether a player wants the game paused: they pressed Start, or their controller has been unplugged for a moment. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s32 type; s32 unk4; s32 held; } Pad;
extern u8 D_800D6B78;
extern s32 D_800D6B8C[];
extern u8 D_800D6B94;
Pad *pad_get_state(s32);

s32 input_check_pause_request(u32 arg0) {
    s32 i;
    Pad *p;

    for (i = 0; i < 2; i++) {
        if (pad_get_state(i)->type == -1) {
            D_800D6B8C[i]++;
        } else {
            D_800D6B8C[i] = 0;
        }
    }
    if (arg0 < 2) {
        p = pad_get_state(arg0);
        if (p->type == -1) {
            if (D_800D6B8C[arg0] >= 2 || (D_800D6B8C[arg0] > 0 && D_800D6B94)) {
                D_800D6B78 = arg0;
                return D_800D6B94 = 1;
            }
        } else if (p->held & 8) {
            D_800D6B78 = arg0;
            return D_800D6B94 = 1;
        }
    }
    D_800D6B94 = 0;
    return 0;
}
