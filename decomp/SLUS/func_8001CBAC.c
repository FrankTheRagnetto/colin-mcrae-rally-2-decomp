/* snd_set_music_volume - Saves the music volume chosen by the player, from 0 to 100. */
typedef unsigned int u32; typedef int s32;
typedef struct { s32 unk0[6]; u32 unk18_0 : 7; u32 unk18_7 : 25; } Obj;
extern Obj D_8004C64C;
void snd_set_music_volume(s32 arg0) {
    D_8004C64C.unk18_0 = arg0;
}
