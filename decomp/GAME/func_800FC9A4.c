/* race_count_lap_crossing - On circuits, adds a lap when a car crosses the start line forwards and takes one away when it goes back over it, never below minus one. */
typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 pos; s16 lap; s16 unk4; s16 unk6; u8 unk8[16]; u8 on; u8 pad[3]; } Car;
typedef struct { s32 unk0, unk4, n; u8 c[0x39]; u8 flag; } Info;
extern Car D_800E2480[];
extern Info D_800E2530;
extern s32 D_800E2538;

void race_count_lap_crossing(s32 arg0, s32 arg1, s32 arg2) {
    Car *c;
    Car *d;

    {
        Car *t = D_800E2480;
        c = (Car *)(arg0 * sizeof(Car) + (u32)t);
    }
    if (arg2 < c->pos) {
        if (arg2 == 0 && arg1 == D_800E2538 - 1) {
            c->lap++;
            c->on = 1;
            if (c->lap == 1000)
                c->lap = 0;
        }
    }
    {
        Car *t = D_800E2480;
        d = (Car *)(arg0 * sizeof(Car) + (u32)t);
    }
    if (d->pos < arg2 && arg2 == D_800E2530.n - 1 && arg1 == 0) {
        d->lap--;
        if (d->lap < -1)
            d->lap = -1;
        if (D_800E2530.flag)
            d->unk6 = 0;
    }
}
