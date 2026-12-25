/* save_write_card_data - Writes game data to a file on the memory card, first creating the file with its title and icon if it does not exist yet. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s8 a, b, c, d; } H4;
extern u8 D_8005A3A4[];
extern H4 D_8005A644;
extern u8 D_8005A648[];
s32 strlen(u8 *);
s32 save_convert_title_letter(u8);
s32 save_check_card(s32);
void MemCardClose(void);
u8 *strncpy(u8 *, u8 *, s32);
s32 MemCardCreateFile(s32, s32, s32);
s32 MemCardOpen(s32, s32, s32);
void MemCardSync(s32, s32, s32 *);
void MemCardWriteData(void *, u16, s32);
s32 save_write_card_data(s32 arg0, s32 arg1, u8 *arg2, s32 arg3, s32 arg4, u8 *arg5) {
    s32 r;
    s32 chan;
    s32 size;
    u8 make = 1;
    s16 i;
    u32 c;
    u8 t;
    chan = ((arg1 & 1) << 4) | (arg1 >> 1);
    r = 0;
    if (arg0 == 0 || arg2 == NULL || arg5 == NULL) return 0x8000;
    r = save_check_card(arg1);
    if (r != 0) return r;
    r = MemCardCreateFile(chan, arg0, 1);
    MemCardSync(0, 0, &r);
    if (r == 6) { make = 0; r = 0; }
    if (r != 0) return r;
    r = MemCardOpen(chan, arg0, 1);
    if (r != 0) return r;
    size = (arg4 + 0x7F) & 0xFF80;
    arg4 = (s32)arg5;
    if (make) {
        arg0 = (s32)D_8005A3A4;
        D_8005A644.d = (u32)(size + 0x21FF) >> 13;
        D_8005A644.a = 0x53;
        D_8005A644.b = 0x43;
        D_8005A644.c = 0x11;
        for (i = 0; i < strlen(arg5); i++) {
            t = *(u8 *)arg4;
            arg4++;
            c = save_convert_title_letter(t);
            if (c & 0xFFFF) { *(u8 *)arg0 = c >> 8; arg0++; *(u8 *)arg0 = c; arg0++; }
        }
        *(u8 *)arg0 = 0;
        strncpy(D_8005A648, D_8005A3A4, 0x40);
        MemCardWriteData(D_8005A648 - 4, 0, 0x2000);
        MemCardSync(0, 0, &r);
        if (r != 0) goto end;
    }
    arg3 += 0x200;
    MemCardWriteData(arg2, arg3, size);
    MemCardSync(0, 0, &r);
end:
    MemCardClose();
    return r;
}
