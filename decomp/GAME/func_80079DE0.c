/* cam_move_driver_head - In the inside view, makes the driver's head lean and shift gently as the car brakes, accelerates and corners, and lines up the car's interior with it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 x, y, z; } V3;
typedef struct { s16 x, y, z, p; } SV;
typedef struct { s32 m[3][3]; V3 t; } Mat;
typedef struct { u8 p0[0x48]; Mat m; } Node;
typedef struct { u8 a, b, id; } Arg;
typedef struct { u8 p0[0x31C]; V3 right, up, fwd; u8 p1[0x3C4 - 0x340]; V3 vel, old; u8 p2[0xABB - 0x3DC]; s8 kind; } Car;
extern s16 D_800D6E2C;
extern s32 D_800D6E34;
extern SV D_800D6E78;
extern Mat D_800DA898;
extern V3 D_800DA8C8;
extern s16 D_800DA8D4;
extern s16 *D_800DA8F8[];
extern Node *D_800DA908[];
extern V3 D_800DA93C[];
extern Node *D_800DA95C[];
extern u8 D_800DA98C[];
extern u8 D_800DA9A0[];
extern Car *D_800DE5D0[];
s32 math_div_fixed(s32, s32);
void math_scale_vector(V3 *, V3 *, s32);
s32 math_dot_product(V3 *, V3 *);
void sys_fill_memory(void *, s32, s32);
void gfx_set_node_rotation(Node *, SV *);
void gfx_set_node_position(Node *, V3 *);
void math_pitch_transform(Mat *, s16);
#define ADD(d, a, b) (d).x = (a).x + (b).x; (d).y = (a).y + (b).y; (d).z = (a).z + (b).z
#define SUB(d, a, b) (d).x = (a).x - (b).x; (d).y = (a).y - (b).y; (d).z = (a).z - (b).z

void cam_move_driver_head(Arg *arg0, Mat *arg1) {
    SV ang;
    V3 dv, tmp, lean, off, pos, dir;
    Car *car;
    s8 kind;

    sys_fill_memory(&ang, 0, 8);
    car = D_800DE5D0[arg0->id];
    if (D_800DA9A0[arg0->id]) {
        D_800DA898 = *arg1;
        D_800DA898.m[0][0] = -arg1->m[0][2];
        D_800DA898.m[1][0] = -arg1->m[1][2];
        D_800DA898.m[2][0] = -arg1->m[2][2];
        D_800DA898.m[0][2] = arg1->m[0][0];
        D_800DA898.m[1][2] = arg1->m[1][0];
        D_800DA898.m[2][2] = arg1->m[2][0];
        D_800DA898.t.x = 0;
        D_800DA898.t.y = 0;
        D_800DA898.t.z = 0;
        math_pitch_transform(&D_800DA898, D_800D6E2C);
        D_800DA8D4 = (D_800DA8D4 + 3) % 4096;
        SUB(dv, car->vel, car->old);
        ang.z = math_div_fixed(math_dot_product(&dv, &car->right), 0x1E0000);
        SUB(dv, car->vel, car->old);
        ang.x = math_div_fixed(math_dot_product(&dv, &car->fwd), 0x1E0000);
        ang.y = *D_800DA8F8[arg0->id];
        D_800D6E78.x += (ang.x - D_800D6E78.x) / 5;
        D_800D6E78.z += (ang.z - D_800D6E78.z) / 5;
        D_800D6E78.y += (ang.y - D_800D6E78.y) / 5;
        if (D_800DA98C[arg0->id]) {
            D_800D6E78 = ang;
        }
        gfx_set_node_rotation(D_800DA95C[arg0->id], &D_800D6E78);
        lean.x = math_div_fixed(-math_dot_product(&dv, &car->right), 0x4CCC);
        if (lean.x < -0x28F) {
            lean.x = -0x28F;
        }
        if (lean.x > 0x1999) {
            lean.x = 0x1999;
        }
        lean.z = math_div_fixed(-math_dot_product(&dv, &car->fwd), 0x4CCC);
        if (lean.z < -0xF5C) {
            lean.z = -0xF5C;
        }
        if (lean.z > 0xF5C) {
            lean.z = 0xF5C;
        }
        lean.y = 0;
        if (D_800DA98C[arg0->id]) {
            D_800DA8C8 = lean;
            D_800DA98C[arg0->id] = 0;
        } else {
            SUB(lean, lean, D_800DA8C8);
            math_scale_vector(&lean, &lean, 0xA3D);
            ADD(D_800DA8C8, D_800DA8C8, lean);
        }
        ADD(tmp, D_800DA93C[arg0->id], D_800DA8C8);
        gfx_set_node_position(D_800DA95C[arg0->id], &tmp);
        sys_fill_memory(&off, 0, 12);
        dir.x = D_800DA95C[arg0->id]->m.m[0][1];
        dir.y = D_800DA95C[arg0->id]->m.m[1][1];
        dir.z = D_800DA95C[arg0->id]->m.m[2][1];
        math_scale_vector(&dir, &dir, D_800D6E34 * -11);
        pos.x = -D_800DA95C[arg0->id]->m.t.x * 11;
        pos.y = -D_800DA95C[arg0->id]->m.t.y * 11;
        pos.z = -D_800DA95C[arg0->id]->m.t.z * 11;
        ADD(pos, pos, dir);
        off.x = off.y = off.z = 0;
        kind = car->kind - 1;
        switch (kind) {
        case 0:
            off.x = 0x4CC2;
            off.y = 0x11E9;
            off.z = -0xF5A;
            break;
        case 4:
            off.y = 0xA3C;
            break;
        case 5:
            off.y = 0x47A4;
            break;
        case 8:
            off.y = 0x18388;
            break;
        case 11:
            off.y = -0x28F0;
            break;
        case 6:
            off.y = 0x51E0;
            break;
        case 9:
            off.y = 0x384A;
            break;
        case 7:
            off.y = 0x3D68;
            break;
        case 10:
            off.y = 0x28EF;
            break;
        case 3:
            off.y = 0x6652;
            break;
        case 2:
            off.y = 0x23D0;
            break;
        case 1:
            off.y = 0x5C1B;
            break;
        }
        ADD(pos, pos, off);
        gfx_set_node_position(D_800DA908[arg0->id], &pos);
    }
}
