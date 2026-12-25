/* car_rattle_front_panel - Shakes the loose panel at the front, most likely the bonnet, up and down on its hinge while the car is moving; it never opens or falls off here. (a best reading, not sure) */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { Vec a, b, c; } Tri;
typedef struct { s16 x, y, z; } SVec;
typedef struct { s32 unk0; void *unk4; u8 pad8[0x44]; s32 unk4C; u8 pad50[0x28]; Tri unk78; } Obj;
typedef struct { u8 pad0[0x72C]; s32 unk72C; } Car;
extern s16 D_800DA53C;
extern Car *D_800DA540;
extern Obj *D_800DA548;
void math_set_matrix_x_axis(void *, void *);
void math_set_matrix_z_axis(void *, void *);
void math_set_matrix_y_axis(void *, void *);
void math_rotate_axes(void *, void *);
void car_place_loose_panel(void);

void car_rattle_front_panel(void) {
    SVec v;
    Tri t;
    SVec *pv;

    if ((D_800DA548->unk4C & 0xF0) == 0x20) {
        if (D_800DA548->unk78.a.x < 0) {
            v.x = 0;
            v.y = 0;
            v.z = D_800DA53C;
        } else {
            v.x = 0;
            v.y = 0;
            v.z = -D_800DA53C;
        }
    } else {
        if (D_800DA548->unk78.a.x > 0) {
            v.x = 0;
            v.y = 0;
            v.z = D_800DA53C;
        } else {
            v.x = 0;
            v.y = 0;
            v.z = -D_800DA53C;
        }
    }
    pv = &v;
    t = D_800DA548->unk78;
    if (D_800DA540->unk72C >= 0x7AF) {
        math_rotate_axes(&t, pv);
    }
    math_set_matrix_x_axis(&t.a, D_800DA548->unk4);
    math_set_matrix_y_axis(&t.b, D_800DA548->unk4);
    math_set_matrix_z_axis(&t.c, D_800DA548->unk4);
    car_place_loose_panel();
}
