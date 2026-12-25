/* gfx_set_zoom - Sets the zoom of the 3D view: a bigger number magnifies more. It is multiplied by the screen width to get the lens distance. */
typedef short s16; typedef int s32;
typedef struct { s32 unk0; s16 unk4; } Hdr;
extern Hdr *D_80049A00;
extern s32 D_80049D50;
extern s32 D_80049D54;
s32 math_mul_fixed(s32, s32);
void SetGeomScreen(s32);

void gfx_set_zoom(s32 arg0) {
    s32 n = D_80049A00->unk4;
    s32 r;

    D_80049D54 = arg0;
    r = math_mul_fixed(arg0, n);
    D_80049D50 = r;
    SetGeomScreen(r);
}
