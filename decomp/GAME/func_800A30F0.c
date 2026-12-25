/* car_clear_records - Wipes the data of a run of cars to zero before a race is set up. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad0[0xB20]; } Rec;
extern Rec *D_800D7064;
void sys_fill_memory(Rec *, s32, s32);

void car_clear_records(s32 arg0, s32 arg1) {
    s32 i;

    for (i = arg0; i < arg0 + arg1; i++) {
        sys_fill_memory(&D_800D7064[i], 0, sizeof(Rec));
    }
}
