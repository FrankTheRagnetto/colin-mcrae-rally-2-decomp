/* replay_restore_car_record - Puts a saved copy of the whole car back in place, but keeps the car's current 3D model links and wheel mounting points. */
typedef int s32; typedef unsigned char u8;
typedef struct { s32 x, y, z; } V3;
typedef struct {
    u8 p0[0x37C]; V3 v37C[4]; u8 p1[0x6D8 - 0x3AC];
    void *p6D8, *p6DC; s32 p6E0[4]; void *p6F0, *p6F4, *p6F8; s32 p6FC[4];
    u8 p2[0xB20 - 0x70C];
} Car;

void replay_restore_car_record(Car *arg0, Car *arg1) {
    s32 a[4], b[4];
    V3 v[4];
    s32 i;
    void *p0, *p1, *p2, *p3, *p4;

    p0 = arg1->p6D8;
    p1 = arg1->p6DC;
    p2 = arg1->p6F0;
    p3 = arg1->p6F4;
    p4 = arg1->p6F8;
    for (i = 0; i < 4; i++) {
        b[i] = arg1->p6FC[i];
        a[i] = arg1->p6E0[i];
        v[i] = arg1->v37C[i];
    }
    *arg1 = *arg0;
    arg1->p6D8 = p0;
    arg1->p6DC = p1;
    arg1->p6F0 = p2;
    arg1->p6F4 = p3;
    arg1->p6F8 = p4;
    for (i = 0; i < 4; i++) {
        arg1->p6FC[i] = b[i];
        arg1->p6E0[i] = a[i];
        arg1->v37C[i] = v[i];
    }
}
