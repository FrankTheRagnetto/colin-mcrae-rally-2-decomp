/* hud_pick_pace_note_picture - Chooses the picture for a pace note: which of the seven bend arrows, flipped for the other side, or the warning sign in yellow or red. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s16 x, y, w, h; } R;
typedef struct { u8 r, g, b, cd; } C;
typedef struct { u32 k : 4; u32 dir : 2; u32 p6 : 11; u32 c : 4; u32 d : 2; u32 hi : 9; } Note;
extern s32 D_800DB2A0, D_800DB2A4, D_800DB2A8, D_800DB2AC, D_800DB2B0, D_800DB2B4, D_800DB2B8, D_800DB2BC;
extern R D_800DB3B0;
u8 race_is_cheat_on(s32);

#define YEL *arg1 = D_800DB2BC; arg4->r = 0xF8; arg4->g = 0xE0; arg4->b = 8;
#define RED *arg1 = D_800DB2BC; arg4->r = 0xF8; arg4->g = 8; arg4->b = 8;
s32 hud_pick_pace_note_picture(Note arg0, s32 *arg1, R *arg2, u8 *arg3, C *arg4) {
    s32 dir = arg0.dir; s32 c = arg0.c; s32 d = arg0.d; s32 k = arg0.k; s32 r; u8 f = 0; if (k != 0) f = k != 9;
    if (dir != 0 || f || c == 14 || c == 2 || c == 1 || d != 0) r = 1; else r = 0;
    arg4->r = 255; arg4->g = 255; arg4->b = 255; arg4->cd = 255;
    if (dir == 1) *arg3 = 1;
    else *arg3 = 0;
    if (race_is_cheat_on(2 | ((k & 16) & c) | ((k & 32) & (s32)arg1))) *arg3 ^= 1;
    switch (k) {
    case 2: *arg1 = D_800DB2B4; break;
    case 3: *arg1 = D_800DB2B0; break;
    case 4: *arg1 = D_800DB2AC; break;
    case 5: *arg1 = D_800DB2A8; break;
    case 6: *arg1 = D_800DB2A8; break;
    case 7: *arg1 = D_800DB2A4; break;
    case 8: *arg1 = D_800DB2A0; break;
    case 1:
    default: *arg1 = D_800DB2B8; break;
    }
    if (c != 0 && dir == 0) { *arg3 = 0; if (c == 2 || c == 14) { YEL } if (c == 1) { RED } }
    if (d != 0) {
        if (d == 1) {
            *arg3 = 0;
            *arg1 = D_800DB2BC;
            arg4->r = 0xF8; arg4->g = 0xE0; arg4->b = 8;
        } else {
            *arg3 = 0;
            *arg1 = D_800DB2BC;
            arg4->r = 0xF8; arg4->g = 8; arg4->b = 8;
        }
    }
    *arg2 = D_800DB3B0;
    return r;
}
