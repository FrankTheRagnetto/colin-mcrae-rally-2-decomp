/* car_add_mud_from_wheel - Adds the mud thrown by one wheel: front wheels dirty their own side of the car in an arc that grows with speed, rear wheels dirty the other areas at random. (a best reading, not sure) */
#define X
typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; u8 pad8[0x14]; } Tex;
extern s32 D_800D6B2C;
extern s32 D_800D6B30[];
extern u8 D_800D6B41;
extern Tex D_800D8FB8[];
s32 rand(void);

void car_queue_mud_spot(s32, s32, s32);
void car_scatter_mud_in_arc(s32, s32, s32, s32, s32, s32, s32, s32);

void car_add_mud_from_wheel(s32 arg0, s32 arg1_) {
    s32 arg1;
    s32 m, i, x, k, l, r, w, h, n, q, n2;
    Tex *p;

    if (arg0 == 2 || arg0 == 3) {
        for (i = 2; i < D_800D6B2C; i++) {
            x = (rand() << 2) * D_800D8FB8[i].w / 32767;
            car_queue_mud_spot(i, x, rand() * D_800D8FB8[i].h / 32767);
        }
    } else {
        arg1 = arg1_;
        k = arg0 != 0;
        p = &D_800D8FB8[k]; q = p->w; h = p->h; r = q * 4; l = r / 5; r = r - l; w = r - l;
        n = h - 8;
        if (arg1 < 0x8000) {
            arg1 = 0;
        } else if (arg1 > 0x18000) {
            arg1 = 0x18000;
        }
        w = w * arg1 / 45875;
        n = n * arg1 / 45875;
        if (w > 32) {
            if (arg0 == 0) {
                if (D_800D6B41 != 0) {
                    car_scatter_mud_in_arc(k, l, h - 1, w, n, 1, -1, 0x4FA);
                } else {
                    car_scatter_mud_in_arc(k, r - 1, 1, w, n, -1, 1, 0x4FA);
                }
            } else {
                if (D_800D6B41 != 0) {
                    car_scatter_mud_in_arc(k, l, 1, w, n, 1, 1, 0x4FA);
                } else {
                    car_scatter_mud_in_arc(k, r - 1, h - 1, w, n, -1, -1, 0x4FA);
                }
            }
        }
    } 
    D_800D6B30[arg0]++;
}
