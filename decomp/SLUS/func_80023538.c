/* save_copy_championship_record - Copies one line of the best championship results over another, used to move lines down when a new one is inserted. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s32 unk0; u32 a : 6; u32 b : 1; u32 c : 7; u32 d : 4; u32 rest : 14; u8 rgb[3]; } Info;
void strcpy(Info *);

void save_copy_championship_record(Info *dst, Info *src) {
    s32 i;

    strcpy(dst);
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
    for (i = 0; i < 3; i++) {
        dst->rgb[i] = src->rgb[i];
    }
}
