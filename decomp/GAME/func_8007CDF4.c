/* cam_watch_car - Makes a player's camera look at a given car, keeping the same kind of view or changing to another one. */
typedef int s32; typedef unsigned char u8; typedef unsigned short u16;
typedef struct { s32 a, b; u8 pad[0x4C]; } E;
extern E D_800DAA54[];
extern u8 D_800DACD4[];
extern E D_800DACE4[];
void cam_change_view(u8, s32, u16, u8, u8);

void cam_watch_car(u8 arg0, s32 arg1, u8 arg2, u8 arg3) {
    if (arg1 == 0) {
        if (D_800DACE4[arg0].b != 8) {
            arg1 = D_800DAA54[arg0 * 2 + D_800DACD4[arg0]].b;
        } else {
            arg1 = 8;
        }
    }
    cam_change_view(arg0, arg1, 0xFFFF, arg2, arg3);
}
