/* gfx_get_wet_spray_kind - Turns the ground under a wheel into the kind of mud or water it throws up, with a separate list for each rally; most grounds throw nothing. */
typedef unsigned char u8; typedef short s16; typedef int s32;
extern s16 D_800E1C36;
extern s16 D_800E1C38;
u8 track_get_rally(void);

s16 gfx_get_wet_spray_kind(s32 arg0) {
    if (arg0 != D_800E1C36) {
        D_800E1C38 = -1;
        switch (track_get_rally()) {
        case 0:
            switch (arg0) {
            case 26:
                D_800E1C38 = 0;
                break;
            case 13:
                D_800E1C38 = 2;
                break;
            case 19:
                D_800E1C38 = 1;
                break;
            }
            break;
        case 4:
            switch (arg0) {
            case 2:
                D_800E1C38 = 3;
                break;
            case 83:
                D_800E1C38 = 4;
                break;
            case 71:
                D_800E1C38 = 5;
                break;
            }
            break;
        case 2:
            switch (arg0) {
            case 28:
                D_800E1C38 = 1;
                break;
            case 29:
                D_800E1C38 = 1;
                break;
            case 26:
            case 34:
                D_800E1C38 = 0;
                break;
            }
            break;
        case 1:
            switch (arg0) {
            case 3:
                D_800E1C38 = 6;
                break;
            case 4:
                D_800E1C38 = 7;
                break;
            case 5:
                D_800E1C38 = 8;
                break;
            case 6:
                D_800E1C38 = 7;
                break;
            case 7:
                D_800E1C38 = 8;
                break;
            case 8:
                D_800E1C38 = 2;
                break;
            case 9:
                D_800E1C38 = 9;
                break;
            case 10:
                D_800E1C38 = 10;
                break;
            case 11:
                D_800E1C38 = 9;
                break;
            case 12:
                D_800E1C38 = 10;
                break;
            case 27:
                D_800E1C38 = 1;
                break;
            }
            break;
        case 5:
            switch (arg0) {
            case 3:
                D_800E1C38 = 3;
                break;
            case 8:
                D_800E1C38 = 3;
                break;
            case 13:
                D_800E1C38 = 3;
                break;
            case 16:
                D_800E1C38 = 3;
                break;
            case 17:
                D_800E1C38 = 3;
                break;
            case 18:
                D_800E1C38 = 3;
                break;
            case 19:
                D_800E1C38 = 3;
                break;
            case 27:
                D_800E1C38 = 3;
                break;
            case 28:
                D_800E1C38 = 3;
                break;
            }
            break;
        case 7:
            switch (arg0) {
            case 19:
                D_800E1C38 = 11;
                break;
            case 20:
                D_800E1C38 = 11;
                break;
            case 15:
                D_800E1C38 = 9;
                break;
            case 26:
            case 31:
                D_800E1C38 = 12;
                break;
            }
            break;
        case 3:
        case 6:
            break;
        }
    }
    D_800E1C36 = arg0;
    return D_800E1C38;
}
