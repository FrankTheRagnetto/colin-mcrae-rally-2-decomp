/* gfx_queue_triangle_like_last - Adds another loose triangle with new corners but the same colour and picture as the one before, a short cut for rain and skid marks. */
typedef short s16; typedef int s32;
typedef struct { s32 hdr[4]; s32 v[6]; } E;
extern s16 D_80049D70;
extern E D_80056EC8[];

void gfx_queue_triangle_like_last(s32 *arg0, s32 *arg1, s32 *arg2) {
    s32 *p, *q;

    if (D_80049D70 > 0 && D_80049D70 < 100) {
        q = D_80056EC8[D_80049D70].hdr;
        p = D_80056EC8[D_80049D70].v;
        *p++ = *arg0++;
        *p++ = *arg0++;
        *p++ = *arg1++;
        *p++ = *arg1++;
        *p++ = *arg2++;
        *p++ = *arg2++;
        *p++ = *q++;
        *p++ = *q++;
        *p++ = *q++;
        *p++ = *q++;
        D_80049D70++;
    }
}
