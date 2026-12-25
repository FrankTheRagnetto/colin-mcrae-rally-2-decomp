/* cam_enter_trackside_view - When the trackside view takes over, hides the car body if that camera is really one fixed to the car. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 a; s16 id; s32 pad[26]; } T;
extern s32 D_800DAEB4[];
extern T *D_800DAEC4;
void cam_finish_bare_view(u8 *, void *);
void cam_enter_trackside_view(u8 *arg0, void *arg1) {
    s16 id = D_800DAEC4[D_800DAEB4[*arg0]].id;
    if (id >= 0x3F5 && id < 0x40B) {
        cam_finish_bare_view(arg0, arg1);
    } else if (id < -0x3F5) {
        if (id >= -0x40B) {
            cam_finish_bare_view(arg0, arg1);
        }
    }
}
