/* sys_init_stage_entry - Prepares one entry of a stage machine, for example one player's race: its first stage, its number, no change pending and no turns counted. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 unk0; u8 unk1; u8 unk2; u32 state : 2; u32 rest : 6; s32 unk4; } Slot;

void sys_init_stage_entry(Slot *slot, u8 arg1, u8 arg2) {
    slot->unk0 = arg1;
    slot->unk1 = arg2;
    slot->unk2 = 0;
    slot->state = 0;
    slot->unk4 = 0;
}
