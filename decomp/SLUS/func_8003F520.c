/* save_probe_card - Asks the memory card in a slot for its state, waits for the answer and hands it back as it is, without accepting a new card. */
typedef unsigned char u8; typedef int s32;
extern u8 D_80048B00[];
extern u8 D_80054B6C[];
void MemCardSync();
void MemCardExist();
void sprintf();

s32 save_probe_card(s32 arg0) {
    s32 out = 0;
    s32 n = ((arg0 & 1) << 4) | (arg0 >> 1);

    MemCardSync(0, 0, 0);
    MemCardExist(n);
    MemCardSync(0, 0, &out);
    sprintf(D_80054B6C, D_80048B00, arg0);
    return out;
}
