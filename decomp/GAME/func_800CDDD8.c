/* trk_get_car_route_point - Tells which point of the stage's route the car is currently at; gives zero if the stage has no route. */
typedef signed char s8; typedef int s32;
typedef struct { s32 unk0; s32 pad[5]; } Entry; /* 0x18 */
typedef struct { s8 pad[0xABA]; s8 idx; } Obj;
extern s32 D_800E2BAC;
extern Entry D_800E2C00[];

s32 trk_get_car_route_point(Obj *arg0) {
    if (D_800E2BAC == 0) {
        return 0;
    }
    return D_800E2C00[arg0->idx].unk0;
}
