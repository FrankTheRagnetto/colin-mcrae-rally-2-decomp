/* menu_free_service_cars - Frees the memory taken by the cars shown in the service area: the shape copies, the lists and the loaded files. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 a[0x26A]; u8 n; u8 b[0x27C - 0x26B]; } T;
extern u8 D_80075D2C;
extern s32 D_80075D30;
extern u8 *D_80079090[12];
extern s32 D_800790C0[12];
extern s32 D_800790F0[12][4];
extern u8 **D_8007A120[12];
extern T D_8007A150[12];
extern u8 *D_8007BF20[12];
s32 sys_free_memory(void *);

s32 menu_free_service_cars(void) {
    s32 i, j;

    for (i = 0; i < 12; i++) {
        if (D_8007A120[i]) {
            for (j = 0; j < D_8007A150[i].n; j++) {
                if (D_8007A120[i][j])
                    sys_free_memory(D_8007A120[i][j]);
            }
            sys_free_memory(D_8007A120[i]);
        }
    }
    for (i = 0; i < 12; i++) {
        if (D_8007BF20[i])
            sys_free_memory(D_8007BF20[i]);
    }
    for (i = 0; i < 12; i++) {
        if (D_80079090[i]) {
            sys_free_memory(D_80079090[i]);
            D_80079090[i] = 0;
        }
        D_800790C0[i] = 0;
        for (j = 0; j < 4; j++)
            D_800790F0[i][j] = 0;
    }
    D_80075D30 = 0;
    D_80075D2C = 0;
    return 1;
}
