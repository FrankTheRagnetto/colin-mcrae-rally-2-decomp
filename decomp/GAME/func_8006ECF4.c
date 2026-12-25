/* ai_unpack_driving_file - Picks one of three driving files for the rival cars according to the difficulty, moves it into place, and finds every table inside it, ending with the lines the rivals follow. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s32 f0; s32 f4; s32 n; s8 k[4]; void *p[4]; } Part;
typedef struct { u8 p[0x88]; } A;
typedef struct { u8 p[0x14]; } B;
typedef struct { u8 p[0x10]; } C;
typedef struct {
    u8 *base;
    s32 *head[6];
    A *a[6];
    B *b[40];
    Part *d[10];
    C *c[10];
    s8 nC, nA, nB, nD;
    u8 *f128;
    u8 *f12C;
} Snd;
extern Snd D_800E70C0;
void sys_copy_memory(u8 *, u8 *, s32);
s32 race_get_difficulty(void);
s32 race_has_rival_cars(void);
s32 cd_get_pack_item_size(void);
u8 *cd_take_next_pack_item(void);
u8 *race_get_time_table_end(void);
void ai_load_racing_lines(u8 *, C **, s32);

u8 *ai_unpack_driving_file(void) {
    u8 *src[3];
    s32 size[3];
    s32 i, j, k;
    u8 *q;
    u8 *p;
    s32 k2, r, za, zb, zc, zd;

    q = race_get_time_table_end();
    src[0] = cd_take_next_pack_item();
    size[0] = cd_get_pack_item_size();
    src[1] = cd_take_next_pack_item();
    size[1] = cd_get_pack_item_size();
    src[2] = cd_take_next_pack_item();
    size[2] = cd_get_pack_item_size();
    r = race_has_rival_cars();
    za = 0x88;
    zb = 0x14;
    zd = 0x20;
    zc = 0x10;
    if ((u8)r) {
        u8 *dst;
        k2 = race_get_difficulty();
        if (q) {
            dst = q;
        } else {
            for (i = 0; i < 3; i++) {
                if (src[i]) {
                    dst = src[i];
                    break;
                }
            }
        }
        if (dst != src[(u8)k2]) {
            sys_copy_memory(dst, src[(u8)k2], size[(u8)k2]);
        }
        q = dst + size[(u8)k2];
        if (dst) {
            D_800E70C0.base = dst;
            p = dst;
            for (i = 0; i < 6; i++) {
                D_800E70C0.head[i] = (s32 *)p;
                p += 4;
            }
            D_800E70C0.nA = *p;
            p += 4;
            for (i = 1; i <= D_800E70C0.nA; i++) {
                D_800E70C0.a[i] = (A *)p;
                p += za;
            }
            D_800E70C0.nB = *p;
            p += 4;
            for (i = 1; i <= D_800E70C0.nB; i++) {
                D_800E70C0.b[i] = (B *)p;
                p += zb;
            }
            D_800E70C0.nC = *p;
            p += 4;
            for (i = 1; i <= D_800E70C0.nC; i++) {
                D_800E70C0.c[i] = (C *)p;
                p += zc;
            }
            D_800E70C0.nD = *p;
            p += 4;
            for (i = 1; i <= D_800E70C0.nD; i++) {
                D_800E70C0.d[i] = (Part *)p;
                p += zd;
            }
            for (i = 1; i <= D_800E70C0.nD; i++) {
                Part *t = D_800E70C0.d[i];
                for (j = 1; j < t->n; j++) {
                    t->p[j] = p;
                    p += t->k[j] * ((t->k[j - 1] + 1) << 2);
                }
            }
            D_800E70C0.f128 = p;
            p += 0x100;
            D_800E70C0.f12C = p;
            ai_load_racing_lines(p + 0x1720, D_800E70C0.c, D_800E70C0.nC);
        }
    }
    return q;
}
