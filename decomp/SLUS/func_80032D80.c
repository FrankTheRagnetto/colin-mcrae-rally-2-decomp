/* trk_build_square_grid - When a stage loads, works out the grid of map squares it is cut into (size, rows, columns), then files every piece of scenery and every invisible wall under the square it stands on. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj { s32 unk0; s32 x; s32 unk8; s32 z; } Obj;
typedef struct Tri { s32 next; s32 pad[6]; } Tri;
typedef struct { s32 x; s32 z; s32 unk8; Obj *objs; s32 unk10; s16 unk14; u16 count; s32 list; } Ent;
typedef struct { s32 x; s32 z; } Org;
extern u8 D_80049E94;
extern u32 D_80049E98;
extern u32 D_80049EA0;
extern Tri *D_80049EA4;
extern s8 D_80049EA8;
extern s32 D_80058378;
extern Ent *D_8005837C;
extern Org D_800583C0;
extern s32 D_800584D0;
extern u32 D_800584D4;
extern s32 D_800584D8;
extern u32 D_800584DC;
void trk_forget_square_grid(void);
void sys_register_cleanup(void (*)(void), s32);

s32 math_mul_fixed(s32, s32);
s32 SquareRoot12_v3(s32);
void trk_sort_scenery_into_squares(void);
Obj *trk_get_next_object_in_square(Obj *);

void trk_build_square_grid(void) {
    u32 i;
    u32 j;
    u32 k;
    u32 minX;
    u32 minD;
    s32 d;
    Obj *o;

    minX = minD = 0x7FFF0000;
    if (D_80049E94 == 0) {
        sys_register_cleanup(trk_forget_square_grid, 0);
        D_80049E94 = 1;
    }
    D_80049EA8 = 1;
    for (i = 0; i < D_80049E98; i++) {
        if ((u32)D_8005837C[i].x < minX) {
            minX = D_8005837C[i].x;
        }
        if (i < D_80049E98 - 1 && D_8005837C[i + 1].z == D_8005837C[i].z) {
            d = __builtin_abs(D_8005837C[i + 1].x - D_8005837C[i].x);
            if ((u32)d < minD) {
                minD = d;
            }
        }
        D_8005837C[i].list = 0;
        D_8005837C[i].count = 0;
    }
    D_80058378 = minD;
    D_800584D8 = D_80058378 / 2;
    D_800584D0 = SquareRoot12_v3(math_mul_fixed(D_80058378, D_80058378) * 2) * 4;
    D_800583C0.x = D_8005837C[0].x;
    D_800583C0.z = D_8005837C[0].z;
    for (j = 1; j < D_80049E98; j++) {
        if (D_800583C0.x > D_8005837C[j].x) {
            D_800583C0.x = D_8005837C[j].x;
        }
        if (D_800583C0.z < D_8005837C[j].z) {
            D_800583C0.z = D_8005837C[j].z;
        }
    }
    D_800584DC = 1;
    while (D_8005837C[D_800584DC - 1].z == D_8005837C[D_800584DC].z && D_800584DC < D_80049E98 - 1) {
        D_800584DC++;
    }
    D_800584D4 = D_80049E98 / D_800584DC;
    for (i = 0; i < D_80049E98; i++) {
        D_8005837C[i].unk10 = 0;
    }
    trk_sort_scenery_into_squares();
    for (i = 0; i < D_80049EA0; i++) {
        Ent *e = &D_8005837C[D_80049EA4[i].next];
        D_80049EA4[i].next = e->list;
        e->list = (s32)&D_80049EA4[i];
        e->count++;
    }
    for (k = 0; k < D_80049E98; k++) {
        for (o = D_8005837C[k].objs; o != 0; o = trk_get_next_object_in_square(o)) {
            o->x -= D_8005837C[k].x;
            o->z -= D_8005837C[k].z;
        }
    }
}
