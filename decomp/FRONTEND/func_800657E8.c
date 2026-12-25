/* race_set_rival_count - Stores how many computer-driven cars take part in an arcade race; two-player races set it to none. */
typedef int s32; typedef unsigned int u32; typedef unsigned char u8;
typedef struct {
    u8 pad[0x66C];
    u32 b0 : 16;
    u32 b16 : 4;
    u32 b20 : 12;
} S;
extern S D_8004FE54;

void race_set_rival_count(s32 arg0) {
    D_8004FE54.b16 = arg0;
}
