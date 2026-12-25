/* ai_start_ghost - Starts the ghost car driving its recorded run from a chosen point. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad[0xABA]; u8 unkABA; u8 padB[0xB1C - 0xABB]; s8 unkB1C; } Obj;
typedef struct { void *a; Obj *b; } S;
extern S D_800DE3A0;
void ai_start_ghost(s16 arg0, s16 arg1) {
    u8 id = D_800DE3A0.b->unkABA;
    replay_start_playback(D_800DE3A0.a, arg0, arg1, D_800DE3A0.b->unkABA);
    D_800DE3A0.b->unkABA = id;
    D_800DE3A0.b->unkB1C = 1;
}
