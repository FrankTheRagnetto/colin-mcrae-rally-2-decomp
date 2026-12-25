/* snd_set_stereo_option - Saves the two-way choice at the bottom of the sound page, most likely stereo or mono. (a best reading, not sure) */
typedef int s32; typedef unsigned int u32; typedef unsigned char u8;
typedef struct {
    u8 pad[0x18];
    u32 lo : 21;
    u32 v : 1;
} S;
extern S D_8004C64C;

void snd_set_stereo_option(s32 arg0) {
    D_8004C64C.v = arg0;
}
