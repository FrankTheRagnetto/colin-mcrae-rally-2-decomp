/* cd_take_next_pack_item - Takes the next item out of a loaded pack file: many small files joined in one, each with its length in front. Gives nothing for an empty item or at the end. */
typedef unsigned char u8; typedef int s32;
extern s32 *D_8005AD7C;
extern s32 *D_8005AD84;
extern s32 D_8005AD88;

static __inline__ s32 atEnd(void) { return D_8005AD7C >= D_8005AD84; }

s32 *cd_take_next_pack_item(void) {
    s32 *r;
    if (atEnd()) return 0;
    r = 0;
    D_8005AD88 = *D_8005AD7C++;
    if (D_8005AD88 != 0) r = D_8005AD7C;
    D_8005AD7C = (s32 *)((u8 *)D_8005AD7C + D_8005AD88);
    return r;
}
