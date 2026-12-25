/* car_reset_wheel_rotation - Puts the wheels of a run of cars back to zero rotation before the race. */
typedef short s16; typedef int s32;
typedef struct { s16 x, y, w, h; } Rect;
extern Rect D_800DE580[];

void car_reset_wheel_rotation(s32 arg0, s32 arg1) {
    s32 i;

    for (i = arg0; i < arg0 + arg1; i++) {
        D_800DE580[i].x = 0;
        D_800DE580[i].y = 0;
        D_800DE580[i].w = 0;
        D_800DE580[i].h = 0;
    }
}
