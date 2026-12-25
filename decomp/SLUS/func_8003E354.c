/* sys_list_add_first - Adds an item at the front of a chained list and counts it; the engine keeps its scene pieces, cameras, lights and scenery this way. */
typedef int s32;
typedef struct { s32 *head; s32 n; } L;
s32 sys_list_add_first(L *arg0, s32 *arg1) {
    if (arg0 == 0) return 0;
    if (arg1 == 0) return 0;
    *arg1 = (s32)arg0->head; arg0->head = arg1; arg0->n++;
    return 1;
}
