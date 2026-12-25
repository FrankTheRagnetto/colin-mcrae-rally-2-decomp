/* cam_get_trackside_spot - Tells which of the stage's trackside cameras a player's view is using. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad0[0x54]; } Slot;
extern Slot D_800DAA54[];
extern u8 D_800DACD4[];
void cam_get_view_kind(u8);
s32 cam_get_slot_trackside_spot(Slot *);

void cam_get_trackside_spot(u8 arg0) {
    cam_get_view_kind(arg0);
    cam_get_slot_trackside_spot(&D_800DAA54[arg0 * 2 + D_800DACD4[arg0]]);
}
