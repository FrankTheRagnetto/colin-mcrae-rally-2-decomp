/* gfx_draw_impact_spark - Draws one spark from a scrape or a crash as a thin streak pointing the way it flies, always turned towards the camera. (a best reading, not sure) */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { u8 r, g, b, cd; } Col;
typedef struct { s32 unk0; Col c4; Col c8; Col cC; } Prim;
typedef struct { s32 unk0; Vec dir; Vec pos; u8 pad1C[0xC]; void *unk28; s32 unk2C; u8 pad30[0xA]; u8 unk3A; } Obj;
typedef struct { u8 pad0[0x48]; Vec unk48; } Cam;
extern Prim D_800DB3E8;
s32 math_mul_fixed(s32, s32);
void math_cross_product(Vec *, Vec *, Vec *);
void math_scale_vector(Vec *, Vec *, s32);
void math_divide_vector(Vec *, Vec *, s32);
s32 math_vector_length(Vec *);
void math_get_matrix_position(void *, void *);
void gfx_queue_world_triangle();
s32 gfx_set_triangle_depth_offset(s32);

void gfx_draw_impact_spark(Obj *arg0, s32 arg1, Cam *arg2) {
    Vec pts[3];
    Vec pos, d, side, len, v;
    s32 n;

    gfx_set_triangle_depth_offset(0x20);
    if (arg0->unk2C <= 0x12FFFF) {
        pos = arg0->pos;
        if (arg0->unk28 != 0) {
            math_get_matrix_position(&d, arg0->unk28);
            pos.x += d.x;
            pos.y += d.y;
            pos.z += d.z;
        }
        math_get_matrix_position(&v, &arg2->unk48);
        v.x -= pos.x;
        v.y -= pos.y;
        v.z -= pos.z;
        math_cross_product(&side, &v, &arg0->dir);
        math_divide_vector(&side, &side, math_vector_length(&side));
        n = math_vector_length(&arg0->dir);
        if (n >= 0x599A) {
            math_divide_vector(&v, &arg0->dir, n);
            math_scale_vector(&v, &v, 0x5999);
            n = 0x5999;
        } else {
            v = arg0->dir;
        }
        math_scale_vector(&side, &side, math_mul_fixed(n, 0x4000));
        math_scale_vector(&len, &v, 0x20000);
        pts[1] = pos;
        pts[0].x = pts[1].x + len.x;
        pts[0].y = pts[1].y + len.y;
        pts[0].z = pts[1].z + len.z;
        pts[2].x = pts[1].x + side.x;
        pts[2].y = pts[1].y + side.y;
        pts[2].z = pts[1].z + side.z;
        pts[1].x -= side.x;
        pts[1].y -= side.y;
        pts[1].z -= side.z;
        D_800DB3E8.c4.b = D_800DB3E8.c8.b = D_800DB3E8.cC.b = D_800DB3E8.c4.g = D_800DB3E8.c8.g = D_800DB3E8.cC.g =
            D_800DB3E8.c4.r = D_800DB3E8.c8.r = D_800DB3E8.cC.r = arg0->unk3A;
        gfx_queue_world_triangle(&pts[0], &pts[1], &pts[2], &D_800DB3E8);
    }
}
