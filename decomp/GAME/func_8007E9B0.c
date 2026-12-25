/* cam_set_trackside_list - Takes the stage's list of trackside cameras from the loaded stage file, and says whether there are any. */
typedef int s32; typedef short s16;
typedef struct { s16 a, id; s32 b[26]; } S;
extern s32 D_800D6E84;
extern S *D_800DAEC4;

s32 cam_set_trackside_list(s32 *p) {
    if (p) {
        D_800D6E84 = *p;
        D_800DAEC4 = (S *)(p + 1);
    } else {
        D_800D6E84 = 0;
        D_800DAEC4 = 0;
    }
    return D_800D6E84 != 0;
}
