/* car_hold_on_start_line - Keeps a car on the start line with the handbrake on; players can rev the engine and computer cars blip the throttle at random. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 p0[0x1B0]; s8 f[8]; u8 p1[0xABA-0x1B8]; s8 aba; u8 p2[0xAE4-0xABB]; s8 ae4; u8 p3[0xB00-0xAE5]; s8 b00; } C;
extern C *D_800DE430;
s32 rand(void);
C *car_get(s32);
s16 car_get_count(void);
s16 *car_get_active_list(void);
s8 car_get_pad_port(s32);
void car_read_player_pad(s32, s32);
void car_hold_on_start_line(s32 arg0) {
    s16 *t;
    s8 r;
    C *c;

    t = car_get_active_list();
    car_get_count();
    c = car_get(t[arg0]);
    D_800DE430 = c;
    c->f[7] = 0;
    c->f[6] = 0;
    c->f[5] = 0;
    c->f[4] = 0;
    c->f[3] = 0;
    c->f[2] = 0;
    c->f[1] = 0;
    c->f[0] = 0;
    r = car_get_pad_port(D_800DE430->aba);
    if (r == -1) {
        if (D_800DE430->ae4 < 0) {
            D_800DE430->ae4++;
            if (D_800DE430->ae4 == 0) {
                D_800DE430->ae4 = rand() % 10 + 5;
            }
        } else if (D_800DE430->ae4 > 0) {
            D_800DE430->ae4--;
            if (D_800DE430->ae4 == 0) {
                D_800DE430->ae4 = -(rand() % 10) - 5;
            }
        } else {
            D_800DE430->ae4 = rand() % 10 + 5;
        }
        if (D_800DE430->ae4 > 0) {
            D_800DE430->f[2] = 0x3F;
        } else {
            D_800DE430->f[2] = 0;
        }
    } else {
        car_read_player_pad(arg0, r);
    }
    D_800DE430->f[5] = 1;
    D_800DE430->f[6] = 0;
    D_800DE430->b00 = 0;
}
