/* save_get_championship_trophy - Tells the best trophy a player has won in the championship at one difficulty: none, third, second or first place. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 lo : 18; u32 slot : 4; u32 hi : 10; u8 pad[0x2C]; } Entry;
typedef struct { u32 a : 2; u32 b : 2; u32 c : 2; u32 rest : 26; u8 pad4[0x648]; } Slot;
extern Entry D_8004E050[];
extern Slot D_8004E97C[];

s32 save_get_championship_trophy(s32 arg0, s32 arg1) {
    Slot *s = &D_8004E97C[D_8004E050[arg0].slot];

    switch (arg1) {
    case 0:
        return s->a;
    case 1:
        return s->b;
    case 2:
        return s->c;
    }
    return 0;
}
