/* car_get_repair_damage_percent - Tells how damaged one of the 11 repairable parts of a player's car is, from 0 to 100, either as it arrived or after the repairs chosen so far; for parts in several pieces it takes the worst one. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 p0[0x106]; u8 a[4]; u8 b[2]; u8 c[4]; u8 d[4]; u8 e, f, g, h; u8 p118[5]; u8 i, j, k; u8 p120[0xF]; } Car;
extern Car D_80078784[];
Car *car_get_carried_state(s32);

s32 car_get_repair_damage_percent(s32 arg0, s32 arg1, u8 arg2) {
    Car *p;
    s32 v = 0;
    s32 m;

    if (arg2) {
        p = car_get_carried_state(arg0);
    } else {
        p = &D_80078784[arg0];
    }
    switch (arg1) {
    case 1:
        v = p->e;
        break;
    case 2:
        v = p->f;
        break;
    case 3:
        m = p->c[0];
        if (m < p->c[1]) m = p->c[1];
        if (m < p->c[2]) m = p->c[2];
        if (m < p->c[3]) m = p->c[3];
        v = m;
        break;
    case 4:
        v = p->g;
        break;
    case 5:
        m = p->d[0];
        if (m < p->d[1]) m = p->d[1];
        if (m < p->d[2]) m = p->d[2];
        if (m < p->d[3]) m = p->d[3];
        v = m;
        break;
    case 6:
        v = p->h;
        break;
    case 7:
        m = p->b[0];
        if (m < p->b[1]) m = p->b[1];
        v = m;
        break;
    case 8:
        v = p->i;
        break;
    case 9:
        v = p->j;
        break;
    case 10:
        v = p->k;
        break;
    case 11:
        m = p->a[0];
        if (m < p->a[1]) m = p->a[1];
        if (m < p->a[2]) m = p->a[2];
        if (m < p->a[3]) m = p->a[3];
        v = m;
        break;
    }
    m = v * 100 / 255;
    if (m == 0 && v != 0) {
        m = 1;
    }
    if (m > 100) {
        m = 100;
    }
    return m;
}
