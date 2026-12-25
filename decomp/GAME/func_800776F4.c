/* cam_start_on_car_view - Starts an on-car view: remembers the car and the camera spot, finds the car parts that may stay visible, then places the camera. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { u8 a[0x6DC]; void *m; } Car;
typedef struct { u8 a[12]; u8 type; } Info;
extern u8 D_800DA680[];
extern u8 D_800DA684[];
extern void *D_800DA924[];
extern void *D_800DA96C[];
extern Car *D_800DE5D0[];
void *gfx_find_node_by_part(void *, s32);
void cam_snap_on_car_view(void *, void *);
Info *car_get_model_info(s32);
s16 car_get_count(void);

void cam_start_on_car_view(u8 *arg0, void *arg1, u8 arg2, u8 arg3) {
    D_800DA680[*arg0] = arg3;
    D_800DA684[*arg0] = arg2;
    if (arg2 < car_get_count()) {
        if (D_800DE5D0[arg2]->m) {
            if (car_get_model_info(arg2)->type == 'C')
                D_800DA96C[arg2] = gfx_find_node_by_part(D_800DE5D0[arg2]->m, 9);
            else
                D_800DA96C[arg2] = gfx_find_node_by_part(D_800DE5D0[arg2]->m, 5);
            D_800DA924[arg2] = gfx_find_node_by_part(D_800DE5D0[arg2]->m, 5);
        }
    }
    cam_snap_on_car_view(arg0, arg1);
}
