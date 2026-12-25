/* save_reset_player_camera - Gives a player's saved settings the standard adjustable chase camera: 1.5 high, 6.5 behind, slight tilt, medium follow speed. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 x, y, z; s16 ang; s32 dist; } Cam;
void save_set_player_camera_record(u8, Cam *);

void save_reset_player_camera(u8 arg0) {
    Cam c;

    c.ang = 0x2D;
    c.x = 0;
    c.y = 0x18000;
    c.z = 0x68000;
    c.dist = 0xE0000;
    save_set_player_camera_record(arg0, &c);
}
