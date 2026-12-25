/* car_hit_round_object - Checks a car against a round piece of scenery and, if they touch, works out where on the car the hit is and which way it pushes back. */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { u8 pad0[0x10]; Vec unk10; Vec unk1C; u8 pad28[4]; Vec unk2C[4]; u8 pad5C[0x30]; Vec *unk8C; Vec *unk90; } Box;
typedef struct { u8 pad0[0x598]; u8 unk598[0x158]; s32 unk6F0; u8 pad6F4[0x3C6]; u8 unkABA; } Car;
extern Vec D_800DBBC0;
extern Vec D_800DD41C;
extern s32 D_800DD428;
extern Vec D_800DE0F4;
extern s32 D_800DE364;
void math_rotate_vector_inverse();
void math_scale_vector(Vec *, Vec *, s32);
void math_divide_vector(Vec *, Vec *, s32);
s32 math_dot_product(Vec *, Vec *);
s32 math_vector_length(Vec *);
s32 car_collide_box_with_cylinder();
void car_start_push_chain();

s32 car_hit_round_object(Car *arg0, Box *arg1, void *arg2) {
    Vec a, b, c, d;
    s32 s, t;
    s32 kind, i;

    kind = (u8)car_collide_box_with_cylinder(arg1, &s, &t, arg2);
    if (kind != 0) {
        math_scale_vector(&a, &arg1->unk10, s);
        math_scale_vector(&b, &arg1->unk1C, t);
        a.x += b.x;
        a.y += b.y;
        a.z += b.z;
        math_rotate_vector_inverse(arg0->unk598, &a, arg0->unk6F0);
        if (kind != 3) {
            if (kind == 1) {
                D_800DD41C = arg1->unk10;
            } else {
                D_800DD41C = arg1->unk1C;
            }
        } else {
            D_800DD41C.x = a.x + arg1->unk90->x;
            D_800DD41C.y = a.y + arg1->unk90->y;
            D_800DD41C.z = a.z + arg1->unk90->z;
            D_800DD41C.x -= D_800DE0F4.x;
            D_800DD41C.y -= D_800DE0F4.y;
            D_800DD41C.z -= D_800DE0F4.z;
            D_800DD41C.y = 0;
            math_divide_vector(&D_800DD41C, &D_800DD41C, math_vector_length(&D_800DD41C));
        }
        math_scale_vector(&c, &D_800DD41C, math_dot_product(&D_800DBBC0, &D_800DD41C));
        d.x = c.x - D_800DBBC0.x;
        d.y = c.y - D_800DBBC0.y;
        d.z = c.z - D_800DBBC0.z;
        arg1->unk90->x += d.x;
        arg1->unk90->y += d.y;
        arg1->unk90->z += d.z;
        for (i = 0; i < 8; i++) {
            arg1->unk8C[i].x += d.x;
            arg1->unk8C[i].y += d.y;
            arg1->unk8C[i].z += d.z;
        }
        for (i = 0; i < 4; i++) {
            Vec *q = (Vec *)arg1 + i;
            Vec *p = ((Box *)q)->unk2C;
            p->x += d.x;
            p->y += d.y;
            p->z += d.z;
        }
        car_start_push_chain(arg0->unkABA, -1, &c, 1);
        D_800DE364 = 0x8000;
        D_800DD428 = 0x1578D;
        return 1;
    }
    return 0;
}
