/* car_update_loose_parts - Every tick, for every car, lets damaged panels come loose, swings the ones that are hanging, and moves the aerials. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u8 p[0xABA]; s8 id; u8 q[0x65]; } C;
typedef struct { s32 on; s32 f4, f8; void (*fn)(void); u8 p[0x3C]; u32 fl; u8 q[0x4C]; } W;
extern W *D_800D6CAC[4];
extern C *D_800DA540;
extern s32 D_800DA544;
extern W *D_800DA548;
extern s32 D_800DB634[];
void car_check_panels_come_loose(void);
void car_compute_panel_flutter(void);
void car_stub_after_damage_update(C *);
void car_update_aerials(s16 *, s16);

void car_update_loose_parts(C *cars, s16 *order, s16 n) {
    s32 i, j;

    i = n; for (i--; i >= 0; i--) {
        D_800DA540 = &cars[order[i]];
        D_800DA544 = D_800DB634[D_800DA540->id];
        car_check_panels_come_loose();
        car_compute_panel_flutter();
        for (j = 3; j >= 0; j--) {
            D_800DA548 = &D_800D6CAC[j][D_800DA540->id];
            if (D_800DA548->on != 0 && (D_800DA548->fl & 1)) {
                if (D_800DA548->fn != NULL) {
                    D_800DA548->fn();
                }
            }
        }
        car_stub_after_damage_update(D_800DA540);
    }
    car_update_aerials(order, n);
}

