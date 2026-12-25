/* cam_copy_view - Copies one camera's view (kind, position, direction, zoom and lift) into another. */
typedef int s32;
typedef struct { s32 w[12]; } Block;
typedef struct { s32 unk0; s32 unk4; Block block; s32 unk38, unk3C, unk40, unk44, unk48, unk4C, unk50; } State;

void cam_copy_view(State *arg0, State *arg1) {
    arg0->unk4 = arg1->unk4;
    arg0->block = arg1->block;
    arg0->unk38 = arg1->unk38;
    arg0->unk3C = arg1->unk3C;
    arg0->unk44 = arg1->unk44;
    arg0->unk48 = arg1->unk48;
    arg0->unk4C = arg1->unk4C;
    arg0->unk40 = arg1->unk40;
    arg0->unk50 = arg1->unk50;
}
