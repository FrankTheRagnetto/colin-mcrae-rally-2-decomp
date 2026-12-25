/* gfx_set_night_ambient_light - Before drawing a night stage, sets the fixed general light and notes whether the car's damaged headlights are at half brightness at that moment. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 b[4]; } B4;
extern const B4 D_8005AE18;
extern u8 D_800E5668;
void gfx_set_scene_ambient_color(B4 *);
u8 *car_get_damage_record(s32);
void gfx_set_night_ambient_light(s32 arg0) {
    B4 sp10 = D_8005AE18;
    gfx_set_scene_ambient_color(&sp10);
    D_800E5668 = car_get_damage_record(arg0)[0x482];
}
