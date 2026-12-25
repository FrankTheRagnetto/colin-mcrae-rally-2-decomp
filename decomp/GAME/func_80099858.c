/* car_clear_damage_records - Wipes the damage records of a run of cars, so they start as new. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad0[0x484]; } Rec;
extern Rec *D_800D6F60;
void sys_fill_memory(Rec *, s32, s32);

void car_clear_damage_records(s32 arg0, s32 arg1) {
    s32 i;

    for (i = arg0; i < arg0 + arg1; i++) {
        sys_fill_memory(&D_800D6F60[i], 0, sizeof(Rec));
    }
}
