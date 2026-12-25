/* car_blank_service_lamp_colors - Makes two small colour sets of a car empty again after its pictures have been reloaded into video memory, so the parts that use them stay invisible. (a best reading, not sure) */
typedef int s32; typedef unsigned char u8; typedef short s16;
typedef struct { s16 x; s16 y; s16 w; s16 h; } RECT;
extern RECT D_800783D4[];
extern RECT D_80078404[];
void sys_fill_memory();
void LoadImage();

void car_blank_service_lamp_colors(s32 arg0) {
    u8 buf[0x20];

    sys_fill_memory(buf, 0, 0x20);
    LoadImage(&D_800783D4[arg0], buf);
    LoadImage(&D_80078404[arg0], buf);
}
