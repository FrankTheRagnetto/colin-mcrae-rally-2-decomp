/* menu_grow_box_one_way - Makes a box grow to full size in one direction only, width or height, while its opening effect runs. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 rate; s32 unk4; s32 unk8; s32 mode; s32 unk10; } Entry;
typedef struct { s32 unk0; s16 unk4; s16 unk6; } Pos;
extern Entry D_8007CD80[];
s32 math_mul_fixed(s32, s32);

void menu_grow_box_one_way(s32 arg0, Pos *arg1, u8 arg2) {
    Entry *e = &D_8007CD80[arg0];

    if (e->mode == 1) {
        if (arg2) {
            arg1->unk4 = math_mul_fixed(arg1->unk4 << 0x10, e->rate) >> 0x10;
        } else {
            arg1->unk6 = math_mul_fixed(arg1->unk6 << 0x10, e->rate) >> 0x10;
        }
    } else if (e->mode == 0) {
        arg1->unk6 = 0;
        arg1->unk4 = 0;
    }
}
