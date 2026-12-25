/* race_set_difficulty - Stores the chosen difficulty: novice, intermediate or expert. */
typedef unsigned int u32; typedef int s32;
typedef struct { s32 unk0[5]; u32 unk14_0 : 10; u32 unk14_10 : 3; u32 unk14_13 : 19; } Obj;
extern Obj D_8004C64C;
void race_set_difficulty(s32 arg0) {
    D_8004C64C.unk14_10 = arg0;
}
