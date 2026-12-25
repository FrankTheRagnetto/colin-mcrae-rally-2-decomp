/* pad_get_state - Gives the current state of one of eight possible controllers; a number out of range gets an empty one. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad[0x6C]; } Entry;
extern Entry D_80057EC4[];
extern Entry D_80058224;

Entry *pad_get_state(s32 arg0) {
    if (arg0 >= 8) {
        return &D_80058224;
    }
    return &D_80057EC4[arg0];
}
