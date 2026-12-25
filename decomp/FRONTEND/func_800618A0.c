/* race_enter_human_player - Marks a starting place as taken by a person. As a guest, whose profile is never saved, the player also starts with the first car, no points, no time and the default camera. */
typedef int s32; typedef unsigned int u32; typedef unsigned char u8;
typedef struct {
    u32 a : 6; u32 b : 7; u32 c : 1; u32 d : 4; u32 grp : 4; u32 e : 4; u32 on : 1; u32 f : 5;
    s32 val; u8 pad[0x28];
} E;
typedef struct { u8 pad[0x14]; u32 a : 21; u32 on : 1; u32 b : 10; u8 pad2[0x3C]; s32 t; u8 pad3[0x5F4]; } G;
extern E D_8004E050[];
extern G D_8004E354[];
void save_copy_shared_camera_to_player(s32);
s32 cam_get_default_view(void);

void race_enter_human_player(u8 arg0, u8 arg1) {
    s32 k = D_8004E050[arg0].grp;

    if (k != 0xF) {
        D_8004E050[arg0].on = arg1;
        D_8004E354[k].on = arg1;
        D_8004E050[arg0].c = 1;
        if (arg1) {
            D_8004E050[arg0].a = 0;
            D_8004E050[arg0].b = 0;
            D_8004E050[arg0].val = 0;
            save_copy_shared_camera_to_player(arg0);
            D_8004E354[arg0].t = cam_get_default_view();
            D_8004E354[k].t = cam_get_default_view();
        }
    }
}
