/* menu_is_setup_item_unchanged - Tells whether a set-up item still has the value it had on arrival at the service area. */
typedef signed char s8; typedef int s32;
typedef struct { s8 f[7]; } Ent;
extern Ent D_80078C74[], D_80078C94[];

s32 menu_is_setup_item_unchanged(s32 arg0, s32 arg1) {
    switch (arg1) {
    case 0:
        return D_80078C74[arg0].f[0] == D_80078C94[arg0].f[0];
    case 1:
        return D_80078C74[arg0].f[1] == D_80078C94[arg0].f[1];
    case 6:
        return D_80078C74[arg0].f[6] == D_80078C94[arg0].f[6];
    case 2:
        return D_80078C74[arg0].f[2] == D_80078C94[arg0].f[2];
    case 3:
        return D_80078C74[arg0].f[3] == D_80078C94[arg0].f[3];
    case 4:
        return D_80078C74[arg0].f[4] == D_80078C94[arg0].f[4];
    case 5:
        return D_80078C74[arg0].f[5] == D_80078C94[arg0].f[5];
    }
    return 0;
}
