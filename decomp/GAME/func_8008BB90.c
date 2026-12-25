/* car_finish_step - Second half of a car's step: moves it, on its wheels or tumbling after a crash, refreshes its drawn position, and fades out to put it back on the road when it needs rescuing. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s16 x, y, z, w; } SV;
typedef struct {
    u8 p0[0xA28]; s32 fA28; u8 p1[0x1E]; SV a; u8 p2[8]; SV b; u8 p3[0x58]; s8 id; u8 p4[0x5C]; u8 fB17; u8 p5; u8 fB19; u8 p6[6];
} C;
extern s32 D_800D6EC4;
extern C *D_800DB1CC;
extern s32 D_800DB1D0;
s32 car_get_damage_record(s32);
s32 math_mul_fixed(s32, s32);
void car_reset_to_road(void);
void car_wobble_damaged_wheels(void);
void car_update_rolling_over(void);
void car_update_on_wheels(void);
void car_update_matrices(void);
void gfx_fade_out_and_in(u8, void (*)(void), s32, s32);

void car_finish_step(C *cars, s16 *order, s16 n) {
    s32 i; C *c;

    i = n; for (i--; i >= 0; i--) {
        D_800DB1CC = &cars[order[i]];
        D_800DB1D0 = car_get_damage_record((s8)D_800DB1CC->id);
        car_wobble_damaged_wheels();
        D_800DB1CC->b.x = D_800DB1CC->a.x; D_800DB1CC->b.y = D_800DB1CC->a.y; D_800DB1CC->b.z = D_800DB1CC->a.z; D_800DB1CC->b.w = D_800DB1CC->a.w;
        if (D_800DB1CC->fB19 != 0) {
            car_update_rolling_over();
        } else {
            car_update_on_wheels();
        }
        car_update_matrices();
        if (D_800DB1CC->fB17 != 0) {
            gfx_fade_out_and_in(D_800DB1CC->id, car_reset_to_road, 0, 1);
        }
        if (D_800DB1CC->fA28 > math_mul_fixed(0xC0000, D_800D6EC4)) {
            D_800DB1CC->fB17 = 1;
        }
    }
}

