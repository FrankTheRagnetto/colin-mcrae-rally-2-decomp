/* car_store_final_damage - When a player finishes, stores the state of the car (worn components, lost parts, broken lamps) in a compact form, once per race, so it can be carried to the next stage. */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad[0xABA]; s8 unkABA; } C;
typedef struct { u8 pad[0x235]; u8 a[0x22]; u8 b[4]; u8 c[3]; u8 set; } S;
typedef struct { u8 pad[0x240]; s32 a[0x22]; u8 pad2[0x1B3]; u8 b[4]; u8 c[3]; u8 pad3[2]; } T;
extern T *D_800D6F60;
extern S *D_800D6F64;
C *car_get();
s32 math_mul_fixed(s32, s32);

void car_store_final_damage(void) {
    s32 n = car_get()->unkABA;
    T *t = &D_800D6F60[n];
    S *s = &D_800D6F64[n];
    s32 i, v;

    if (s->set == 0) {
        s->set = 1;
        for (i = 0; i < 0x22; i++) {
            v = math_mul_fixed(t->a[i], 0xFF0000) >> 16;
            if (v >= 0x100) {
                v = 0xFF;
            }
            s->a[i] = v;
        }
        for (i = 0; i < 3; i++) {
            s->c[i] = t->c[i];
        }
        for (i = 0; i < 4; i++) {
            s->b[i] = t->b[i];
        }
    }
}
