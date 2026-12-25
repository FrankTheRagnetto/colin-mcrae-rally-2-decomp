/* cam_cycle_view - Moves the player on to the next camera view that is allowed, wrapping round to the first, and switches to it. */
typedef int s32; typedef unsigned char u8; typedef unsigned short u16;
typedef struct { s32 a, b; u8 pad[0x4C]; } E;
extern E D_800DAA54[];
extern u8 D_800DACD4[];
u8 cam_can_cycle_to_view(u8, s32);
u8 cam_get_watched_car(u8);
void cam_change_view(u8, s32, u16, u8, u8);

static inline u8 slot(s32 n) {
    return D_800DACD4[n] + n * 2;
}

s32 cam_cycle_view(u8 arg0) {
    s32 i = D_800DAA54[slot(arg0)].b;

    do {
        i++;
        if (i == 11) {
            i = 0;
        }
    } while (!cam_can_cycle_to_view(arg0, i));
    cam_change_view(arg0, i, 0xFFFF, cam_get_watched_car(arg0), 1);
    return i;
}
