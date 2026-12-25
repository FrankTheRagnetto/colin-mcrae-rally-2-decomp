/* SpuSetKey - Sony library function (LIBSPU). */
typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
extern volatile s32 D_8004A104;
extern volatile s32 D_8004A12C;
extern volatile s32 D_8004A130;
extern volatile s32 D_8004A164;
extern u16 *D_8004B730;
extern u16 D_8005A878[]; extern u16 D_8005A87C[];
#define F(n) (*(volatile u16 *)((unsigned char *)D_8005A878 + n * 2))
#define G(n) (*(volatile u16 *)((unsigned char *)p + n * 2))
void SpuSetKey(s32 arg0, u32 arg1) {
    u32 hi; u16 * p; u32 t;
    

    arg1 &= 0xFFFFFF;
    hi = arg1 >> 0x10;
    switch (arg0) {
    case 1:
        if (D_8004A164 & 1) {
            
            #define A F(0)
            #define B F(1)
            #define C F(2)
            #define E F(3)
            A = arg1;
            B = hi;
            D_8004A130 |= 1;
            D_8004A12C |= arg1;
            if (C & arg1) {
                C &= ~arg1;
            }
            if (E & hi) {
                E &= ~hi;
            }
        } else {
            D_8004B730[0xC4] = arg1;
            D_8004B730[0xC5] = hi;
            D_8004A104 |= arg1;
        }
        break;
    case 0:
        if (D_8004A164 & 1) {
            
            t = *(u16 *)D_8005A878; F(2) = arg1; F(3) = hi;
            D_8004A130 |= 1;
            D_8004A12C &= ~arg1;
            if (F(0) & arg1) {
                F(0) &= ~arg1;
            }
            if (F(1) & hi) {
                F(1) &= ~hi;
            }
        } else {
            D_8004B730[0xC6] = arg1;
            D_8004B730[0xC7] = hi;
            D_8004A104 &= ~arg1;
        }
        break;
    }
}
