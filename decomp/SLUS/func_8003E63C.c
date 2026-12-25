/* PadStartCom - Sony library function (LIBPAD). */
typedef unsigned char u8; typedef int s32;
typedef struct { volatile s32 stat, mask; } Irq;
void EnterCriticalSection(void);
void ExitCriticalSection(void);
void SysDeqIntRP(s32, u8 *);
void SysEnqIntRP(s32, u8 *);
void ChangeClearRCnt(s32, s32);
extern void (*D_80049F18)(s32);
extern s32 D_80049F48;
extern volatile s32 D_80049F4C;
extern u8 D_80049F74[];
extern Irq *D_8004B3A0;
extern s32 D_80059484[];

void PadStartCom(void) {
    D_80049F4C = 0;
    EnterCriticalSection();
    SysDeqIntRP(2, D_80049F74);
    SysEnqIntRP(2, D_80049F74);
    D_8004B3A0->stat = -2;
    D_8004B3A0->mask |= 1;
    ChangeClearRCnt(3, 0);
    ExitCriticalSection();
    D_80049F18(D_80049F48);
    D_80049F18(D_80049F48 + 0xF0);
    D_80059484[0] = D_80059484[1] = 0;
    D_80049F4C = 1;
}
