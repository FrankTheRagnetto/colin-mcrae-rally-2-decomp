/* car_place_collision_box_corners - Works out the four corners, seen from above, of a car's collision box from its centre, length, width and direction. */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 x, y, z; } Vec;
typedef struct {
    s32 w;
    s32 h;
    s32 y;
    s32 unkC;
    Vec right;
    Vec up;
    s32 unk28;
    Vec corner[4];
} Quad;
void math_scale_vector(Vec *, Vec *, s32);

void car_place_collision_box_corners(Quad *arg0, Vec *arg1) {
    Vec a;
    Vec b;
    s32 i;
    Vec *v;

    math_scale_vector(&a, &arg0->right, arg0->w);
    math_scale_vector(&b, &arg0->up, arg0->h);
    arg0->corner[1].x = a.x + b.x;
    arg0->corner[1].y = a.y + b.y;
    arg0->corner[1].z = a.z + b.z;
    arg0->corner[0].x = a.x - b.x;
    arg0->corner[0].y = a.y - b.y;
    arg0->corner[0].z = a.z - b.z;
    math_scale_vector(&a, &a, 0xFFFF0000);
    arg0->corner[2].x = a.x - b.x;
    arg0->corner[2].y = a.y - b.y;
    arg0->corner[2].z = a.z - b.z;
    arg0->corner[3].x = a.x + b.x;
    arg0->corner[3].y = a.y + b.y;
    arg0->corner[3].z = a.z + b.z;
    for (i = 0; i < 4; i++) {
        v = (Vec *)((s32)arg0 + i * 12 + 0x2C);
        v->x += arg1->x;
        v->y += arg1->y;
        v->z += arg1->z;
        arg0->corner[i].y = arg0->y;
    }
}
