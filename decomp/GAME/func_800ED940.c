/* ai_finish_rival_step - Last part of a rival car's movement each tick: turns the wheels, sets the car on the ground and places its body. */
typedef int s32; typedef unsigned char u8; typedef unsigned short u16; typedef short s16; typedef signed char s8;
typedef struct {
    u8 pad0[0xA4A]; u16 a[4]; u8 pad1[8]; u16 b[4]; u8 pad2[0x58]; s8 id; u8 pad3[0x65];
} Car;
extern Car *D_800DB1CC;
extern s32 D_800DB1D0;
s32 car_get_damage_record(s32);
void car_wobble_damaged_wheels(void);
void ai_settle_car_on_ground(void);
void ai_place_car_body(void);

void ai_finish_rival_step(Car *arg0, s16 *arg1, s16 arg2) {
    s32 i;

    i = arg2;
    for (i--; i >= 0; i--) {
        Car *p;
        D_800DB1CC = &arg0[arg1[i]];
        D_800DB1D0 = car_get_damage_record(D_800DB1CC->id);
        car_wobble_damaged_wheels();
        p = D_800DB1CC;
        p->b[0] = p->a[0];
        p->b[1] = p->a[1];
        p->b[2] = p->a[2];
        p->b[3] = p->a[3];
        ai_settle_car_on_ground();
        ai_place_car_body();
    }
}
