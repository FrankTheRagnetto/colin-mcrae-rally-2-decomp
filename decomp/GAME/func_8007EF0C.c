/* car_build_file_path - Builds the disc folder and file name for a car: cars are split five at a time into the folders cars1 to cars4, the rest sit in the main folder. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern u8 D_8005B3F0[], D_8005B3FC[], D_8005B408[], D_8005B414[], D_8005B420[], D_800DAED8[];
void *loading_get_cars_folder(void);
s32 car_get_file_name(s32);
void sprintf(u8 *, u8 *, void *, s32);
#define F(t) sprintf(D_800DAED8, t, loading_get_cars_folder(), car_get_file_name(arg0));

u8 *car_build_file_path(s32 arg0) {
    if (arg0 < 5) {
        F(D_8005B3F0)
    } else if (arg0 < 10) {
        F(D_8005B3FC)
    } else if (arg0 < 15) {
        F(D_8005B408)
    } else if (arg0 < 20) {
        F(D_8005B414)
    } else {
        F(D_8005B420)
    }
    return D_800DAED8;
}
