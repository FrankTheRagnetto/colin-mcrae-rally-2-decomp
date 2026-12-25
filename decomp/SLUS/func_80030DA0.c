/* trk_get_next_object_in_square - From one scenery object, gives the next one standing on the same track square, or nothing at the end. */
typedef int s32; typedef unsigned int u32;
typedef struct { s32 pad[5]; u32 tag; } Obj;

s32 trk_get_next_object_in_square(Obj *arg0) {
    u32 addr = arg0->tag & 0xFFFFFF;

    if (addr == 0) {
        return 0;
    }
    return addr | 0x80000000;
}
