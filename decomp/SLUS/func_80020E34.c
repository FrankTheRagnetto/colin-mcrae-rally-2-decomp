/* trk_set_rally - Stores which rally (country) is going to be driven. */
typedef int s32; typedef unsigned int u32; typedef unsigned char u8;
typedef struct {
    u8 pad[0x66C];
    u32 lo : 20;
    u32 v : 5;
} S;
extern S D_8004FE54;

void trk_set_rally(s32 arg0) {
    D_8004FE54.v = arg0;
}
