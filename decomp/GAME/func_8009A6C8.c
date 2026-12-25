/* pad_vibrate_on_impact - Shakes the player's controller when the car hits something or lands hard, stronger the faster the car is moving. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
typedef struct { u8 a[0xABA]; s8 idx; } Car;
typedef struct { s32 a; s32 flags; } Pad;
extern u8 D_800D6FE0;
Pad *pad_get_settings(s32);
s8 car_get_pad_port(s32);
s32 math_vector_length(void *);

static inline void vib(s32 port, u8 v, s32 mode) {
    s32 t = v >> 3;
    u8 n = t;
    if (t == 0)
        n = 1;
    pad_start_vibration(port, v, n, mode);
}

void pad_vibrate_on_impact(Car *arg0, void *arg1) {
    s32 port = car_get_pad_port(arg0->idx);
    s32 s;
    u8 v;

    if (D_800D6FE0 && port >= 0 && port < 2 && (pad_get_settings(port)->flags & 8)) {
        s = math_vector_length(arg1);
        if (s >= 0xCCD) {
            v = s > 0x10000 ? 255 : (s * 255) >> 16;
            if (v > 200) {
                vib(port, v, 4);
            } else {
                u8 w = v + 0x50 > 255 ? 255 : v + 0x50;
                vib(port, w, 0);
            }
        }
    }
}
