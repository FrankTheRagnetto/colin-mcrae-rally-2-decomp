/* car_push_touching_cars - Moves a car by the same amount as the one pushing it, then does the same to every car touching it, so a queue of cars moves together. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { u8 pad0[0x28]; u8 unk28, unk29; Vec unk2C[4]; u8 pad5C[0x38]; } Hit;
typedef struct { u8 pad0[0x244]; Vec unk244[8]; Vec unk2A4; } Node;
extern Hit D_800DB838[];
extern u8 D_800DBBB4[];
extern u8 D_800DBBDC[];
extern u8 D_800DBBE4[][6];
extern Vec D_800DBC10;
extern u8 D_800DE398;
Node *car_get(s32);

void car_push_touching_cars(u8 arg0) {
    Node *n;
    u8 i;

    if (D_800DBBB4[arg0] == 0) {
        D_800DBBB4[arg0] = 1;
        n = car_get(arg0);
        n->unk2A4.x += D_800DBC10.x;
        n->unk2A4.y += D_800DBC10.y;
        n->unk2A4.z += D_800DBC10.z;
        for (i = 0; i < 8; i++) {
            Vec *q = (Vec *)(i * sizeof(Vec) + (u32)n);
            Vec *p = ((Node *)q)->unk244;
            p->x += D_800DBC10.x;
            p->y += D_800DBC10.y;
            p->z += D_800DBC10.z;
        }
        if (D_800DE398 != 0) {
            Hit *h = &D_800DB838[arg0];
            if (h->unk28 != 0) {
                for (i = 0; i < 4; i++) {
                    Vec *q = (Vec *)(i * sizeof(Vec) + (u32)h);
                    Vec *p = ((Hit *)q)->unk2C;
                    p->x += D_800DBC10.x;
                    p->y += D_800DBC10.y;
                    p->z += D_800DBC10.z;
                }
            }
        }
        for (i = 0; i < D_800DBBDC[arg0]; i++) {
            car_push_touching_cars(D_800DBBE4[arg0][i]);
        }
    }
}
