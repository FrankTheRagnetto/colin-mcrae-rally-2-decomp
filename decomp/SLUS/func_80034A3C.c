/* AddPrim - Sony library function (LIBGPU). */
typedef unsigned int u32;
typedef struct { u32 addr : 24; u32 len : 8; } P_TAG;

void AddPrim(P_TAG *ot, P_TAG *p) {
    p->addr = ot->addr;
    ot->addr = (u32)p;
}
