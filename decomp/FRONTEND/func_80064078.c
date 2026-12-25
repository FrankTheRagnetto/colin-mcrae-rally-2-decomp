/* save_copy_shared_camera_to_player - Gives a player the adjustable chase camera kept in the general settings, instead of one of their own; used for a guest player. */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 a[3]; s32 b; s32 c; } Info;
void sys_fill_memory(void *, s32, s32);
void cam_get_default_custom_view(void *, s32 *, s32 *);
void save_set_player_camera_record(s32, Info *);

void save_copy_shared_camera_to_player(u8 arg0) {
    Info info;

    sys_fill_memory(&info, 0, sizeof(info));
    cam_get_default_custom_view(&info, &info.b, &info.c);
    save_set_player_camera_record(arg0, &info);
}
