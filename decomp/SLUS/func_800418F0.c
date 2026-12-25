/* _spu_gcSPU - Sony library function (LIBSPU). */
typedef int s32; typedef unsigned int u32;
typedef struct { u32 addr; u32 size; } Mem;
extern s32 D_8004B794;
extern Mem *D_8004B798;

void _spu_gcSPU(void) {
    s32 i, j, n; Mem *p, *q; u32 a, b;
    u32 addr, size;

    for (i = 0; i <= D_8004B794;) {
        if (D_8004B798[i].addr & 0x80000000) {
            j = i + 1; while (1) {
                if (D_8004B798[j].addr != 0x2FFFFFFF) break;
                j++;
            }
            if ((D_8004B798[j].addr & 0x80000000) &&
                (D_8004B798[j].addr & 0xFFFFFFF) == (D_8004B798[i].addr & 0xFFFFFFF) + D_8004B798[i].size) {
                D_8004B798[j].addr = 0x2FFFFFFF;
                D_8004B798[i].size += D_8004B798[j].size;
                continue;
            }
        }
        i++; 
    }
    for (i = 0; i <= D_8004B794; i++) {
        if (D_8004B798[i].size == 0) {
            D_8004B798[i].addr = 0x2FFFFFFF;
        }
    }
    for (i = 0; i <= D_8004B794; i++) {
        if (D_8004B798[i].addr & 0x40000000) {
            break;
        }
        for (j = i + 1; j <= D_8004B794; j++) {
            if (D_8004B798[j].addr & 0x40000000) {
                break;
            }
            if ((D_8004B798[j].addr & 0xFFFFFFF) < (D_8004B798[i].addr & 0xFFFFFFF)) {
                addr = D_8004B798[i].addr;
                size = D_8004B798[i].size;
                D_8004B798[i].addr = D_8004B798[j].addr;
                D_8004B798[i].size = D_8004B798[j].size;
                D_8004B798[j].addr = addr;
                D_8004B798[j].size = size;
            }
        }
    }
    for (i = 0; i <= D_8004B794; i++) {
        if (D_8004B798[i].addr & 0x40000000) {
            break;
        }
        if (D_8004B798[i].addr == 0x2FFFFFFF) {
            D_8004B798[i].addr = D_8004B798[D_8004B794].addr;
            D_8004B798[i].size = D_8004B798[D_8004B794].size;
            D_8004B794 = i;
            break;
        }
    }
    for (i = D_8004B794 - 1; i >= 0; i--) {
        if (!(D_8004B798[i].addr & 0x80000000)) {
            break;
        }
        D_8004B798[i].addr = (D_8004B798[i].addr & 0xFFFFFFF) | 0x40000000;
        D_8004B798[i].size += D_8004B798[D_8004B794].size;
        D_8004B794 = i;
    }
}
