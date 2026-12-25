/* car_get_rally_setup - Picks a ready-made car set-up for the current rally; four of the rallies have their own and the others share one. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 b[7]; } Rec;
extern Rec D_800D6F3C[];
u8 track_get_rally(void);

Rec *car_get_rally_setup(void) {
    s32 i;

    switch (track_get_rally()) {
    case 3:
        i = 1;
        break;
    case 5:
        i = 2;
        break;
    case 7:
        i = 3;
        break;
    case 8:
        i = 4;
        break;
    case 1:
    case 2:
    case 4:
    case 6:
    default:
        i = 0;
        break;
    }
    return &D_800D6F3C[i];
}
