/* menu_get_setup_item - Gives the value now chosen for one item of a player's car set-up, as the menu shows it. */
typedef signed char s8; typedef int s32;
typedef struct { s8 f[7]; } Ent;
extern Ent D_80078C94[];

s8 menu_get_setup_item(s32 arg0, s32 arg1) {
    switch (arg1) {
    case 0:
        return D_80078C94[arg0].f[0];
    case 1:
        return D_80078C94[arg0].f[1];
    case 6:
        return D_80078C94[arg0].f[6] / 10;
    case 2:
        return D_80078C94[arg0].f[2] / 10;
    case 3:
        return D_80078C94[arg0].f[3] / 10;
    case 4:
        return D_80078C94[arg0].f[4] / 10;
    case 5:
        return D_80078C94[arg0].f[5] / 10;
    }
    return 0;
}
