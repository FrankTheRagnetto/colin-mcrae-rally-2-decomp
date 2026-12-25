/* CdIntToPos - Sony library function (LIBCD). */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 minute, second, sector, track; } CdlLOC;
#define itob(i) ((i) / 10 * 16 + (i) % 10)
CdlLOC *CdIntToPos(s32 i, CdlLOC *p) {
s32 q, m; i += 150; q = i / 75; i = i % 75; m = q / 60; q = q % 60;
p->sector = itob(i); p->second = itob(q); p->minute = itob(m);
    return p;
}
