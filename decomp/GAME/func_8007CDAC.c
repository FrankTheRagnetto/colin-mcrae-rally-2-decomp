/* cam_get_watched_car - Tells which car a player's camera is looking at. */
typedef unsigned char u8;
typedef struct { u8 unk0[2]; u8 unk2; u8 pad[0x51]; } Entry;
extern Entry D_800DAA54[];
extern u8 D_800DACD4[];

u8 cam_get_watched_car(u8 arg0) {
    return D_800DAA54[arg0 * 2 + D_800DACD4[arg0]].unk2;
}
