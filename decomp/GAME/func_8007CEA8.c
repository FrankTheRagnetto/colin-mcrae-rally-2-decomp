/* cam_set_sway - Starts or stops the gentle swing of the camera around the car, fading it in and out; the pause menu uses it on one line of the camera settings. (a best reading, not sure) */
typedef unsigned char u8; typedef short s16; typedef int s32;
extern s16 D_800DAA44[];
extern s32 D_800DAC4C[];
extern s32 D_800DACC4[];

void cam_set_sway(s32 arg0, u8 arg1) {
    if (arg1 && D_800DAC4C[arg0] != 2) {
        if (D_800DAC4C[arg0] == 0) {
            D_800DAA44[arg0] = 0;
            D_800DACC4[arg0] = 0;
        }
        D_800DAC4C[arg0] = 1;
    }
    if (!arg1 && D_800DAC4C[arg0] != 0) {
        D_800DAC4C[arg0] = 3;
    }
}
