/* car_set_service_glass_state - Changes the look of one of the eight windows or lamps of the car in the service area: whole, damaged or broken. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;
typedef struct { u8 pad[0x26]; s16 p0; u8 a[2]; s16 p1; u8 b[2]; s16 p2; u8 c[2]; s16 p3; u8 d[2]; s16 r0; u8 e[2]; s16 r1; u8 f[2]; s16 r2; u8 g[2]; s16 r3; u8 h[2]; s16 q0; u8 k[2]; s16 q1; u8 l[2]; s16 q2; u8 m[2]; s16 q3; } Dat;
typedef struct { s32 k0; Dat *d; } Mod;
typedef struct { u8 pad[0x10]; Mod *m; } Obj;
typedef struct { u8 pad[0x24]; Obj *o; u8 pad28[180 - 0x28]; } Car;
typedef struct { u8 pad[0xE]; u16 x[3]; u16 y[2]; u16 z[2]; } Set;
extern Car D_80077EC4[];
extern Set D_80078304[];

void car_set_service_glass_state(s32 i, s32 k, u8 w) {
    Mod *m;
    s16 x, y, z;

    if (D_80077EC4[i].o == 0) return;
    m = D_80077EC4[i].o->m;
    switch (k) {
    case 0:
    default:
        x = D_80078304[i].x[0];
        z = D_80078304[i].z[0];
        y = D_80078304[i].y[0];
        break;
    case 1:
        x = D_80078304[i].x[1];
        z = D_80078304[i].z[1];
        y = D_80078304[i].y[1];
        break;
    case 2:
        x = D_80078304[i].x[2];
        z = D_80078304[i].z[1];
        y = D_80078304[i].y[1];
        break;
    }
    switch (w) {
    case 0: m->d->p3 = x; break;
    case 1: m->d->p0 = x; break;
    case 2: m->d->p1 = x; break;
    case 3: m->d->p2 = x; break;
    case 4: m->d->q0 = z; m->d->q1 = z; break;
    case 5: m->d->q2 = z; m->d->q3 = z; break;
    case 6: m->d->r0 = y; m->d->r1 = y; break;
    case 7: m->d->r2 = y; m->d->r3 = y; break;
    }
}
