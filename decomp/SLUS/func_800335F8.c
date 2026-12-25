/* trk_set_max_visible_squares - Sets how many map squares may be drawn at once, never more than 32, and gives back the old limit: 16 with the normal view, 12 with the smaller split-screen one. */
typedef int s32;
extern s32 D_80049EAC;

s32 trk_set_max_visible_squares(s32 arg0) {
    s32 old = D_80049EAC;
    if (arg0 < 0x21) {
        D_80049EAC = arg0;
    } else {
        D_80049EAC = 0x20;
    }
    return old;
}
