/* cam_blend_views - Mixes two cameras by a given share (position, direction, zoom and height lift) to make the smooth glide from one view to another. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad[8]; u8 unk8[0x30]; s32 unk38, unk3C, unk40, unk44, unk48, unk4C, unk50; } Cam;
void math_blend_transforms();
s32 math_mul_fixed();

void cam_blend_views(Cam *arg0, Cam *arg1, Cam *arg2, s32 arg3) {
    math_blend_transforms(arg0->unk8, arg1->unk8, arg2->unk8, arg3, arg3, arg3, 1);
    arg0->unk38 = arg1->unk38 + math_mul_fixed(arg2->unk38 - arg1->unk38, arg3);
    arg0->unk3C = arg1->unk3C + math_mul_fixed(arg2->unk3C - arg1->unk3C, arg3);
    arg0->unk44 = arg1->unk44 + math_mul_fixed(arg2->unk44 - arg1->unk44, arg3);
    arg0->unk48 = arg1->unk48 + math_mul_fixed(arg2->unk48 - arg1->unk48, arg3);
    arg0->unk4C = arg1->unk4C + math_mul_fixed(arg2->unk4C - arg1->unk4C, arg3);
    arg0->unk40 = arg1->unk40 + math_mul_fixed(arg2->unk40 - arg1->unk40, arg3);
    arg0->unk50 = arg1->unk50 + math_mul_fixed(arg2->unk50 - arg1->unk50, arg3);
}
