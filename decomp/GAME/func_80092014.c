/* snd_queue_speech - Adds one spoken word to the end of the co-driver's waiting list, which holds twenty. */
typedef int s32; typedef unsigned int u32;
typedef struct { s32 id; s32 handle; u32 b0 : 1; u32 used : 1; u32 rest : 30; } Slot;
extern Slot D_800DB2C0[];

void snd_queue_speech(s32 arg0) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if (!D_800DB2C0[i].used) {
            D_800DB2C0[i].used = 1;
            D_800DB2C0[i].id = arg0;
            D_800DB2C0[i].b0 = 0;
            D_800DB2C0[i].handle = -1;
            i = 20;
        }
    }
}
