/* cam_leave_view - When the player starts leaving a view fixed to the car, makes the car body visible again and hands over to the next view. */
typedef unsigned int u32;
typedef struct { u32 x0; u32 state; } S;
void cam_leave_on_car_view(S *);
void cam_leave_trackside_view(S *);

void cam_leave_view(S *arg0) {
    switch (arg0->state) {
    case 1:
    case 2:
    case 10:
        cam_leave_on_car_view(arg0);
        break;
    case 7:
        cam_leave_trackside_view(arg0);
        break;
    }
}
