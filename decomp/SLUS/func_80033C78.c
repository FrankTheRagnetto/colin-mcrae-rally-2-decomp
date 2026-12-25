/* cd_find_file_in_index - Finds a file on the disc from its name through the quick index, giving its place and size, without searching the disc itself. */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u32 size : 24; u32 k0 : 8; u32 off : 24; u32 k1 : 8; } Entry;
typedef struct { u16 n; u8 a[6]; Entry e[1]; } Dir;
typedef struct { s32 unk0; s32 size; } File;
extern Dir *D_8001AE6C;
extern u8 D_80049150[8];
s32 strlen(u8 *);
void CdIntToPos(s32, File *);

static inline void hash(u8 *s, u8 *key) {
    s32 len = strlen(s);
    u8 x = ~len;
    u8 sum = len;
    s32 i, a, k;
    u8 *q;

    for (i = 0; i < len; i++) {
        q = &s[i];
        k = i % 8;
        a = q[0] * D_80049150[k];
        x ^= a + (q[1] + D_80049150[(i + 1) % 8]);
        sum += a;
    }
    key[0] = x;
    key[1] = sum;
}

static inline Entry *find(u8 *key) {
    s32 i;

    for (i = 0; i < D_8001AE6C->n; i++) {
        if (key[0] == D_8001AE6C->e[i].k0 && key[1] == D_8001AE6C->e[i].k1)
            return &D_8001AE6C->e[i];
    }
    return 0;
}

s32 cd_find_file_in_index(File *arg0, u8 *arg1) {
    u8 key[2];
    Entry *e;

    hash(arg1, key);
    e = find(key);
    if (!e)
        return 0;
    CdIntToPos(e->off, arg0);
    arg0->size = e->size;
    return 1;
}
