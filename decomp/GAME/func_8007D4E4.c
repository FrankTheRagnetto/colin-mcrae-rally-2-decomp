/* cam_can_cycle_to_view - Decides which views the change-camera button may offer: only the driving views, never trackside or looking back, and only if that view is ready. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 b[8]; } Rec;
typedef struct { s32 unk0; Rec *r; } Tab;
Tab *race_get_state_table(void);
u8 cam_has_cockpit_view(u8);
s32 cam_get_trackside_count(void);

s32 cam_can_cycle_to_view(u8 arg0, u32 arg1) {
    u8 a = 0;
    s32 ret;
    u8 b;

    switch (arg1) {
    case 1:
    case 3:
    case 4:
    case 5:
        a = 1;
        break;
    case 2:
        a = race_get_state_table()->r[arg0].b[0] != 8;
        break;
    }
    ret = 0;
    if (a) {
        b = 0;
        switch (arg1) {
        case 1:
        case 2:
        case 4:
        case 5:
        case 6:
        case 10:
            b = 1;
            break;
        case 7:
            b = cam_get_trackside_count() != 0;
            break;
        case 3:
            b = cam_has_cockpit_view(arg0);
            break;
        }
        if (b) ret = 1;
    }
    return ret;
}
