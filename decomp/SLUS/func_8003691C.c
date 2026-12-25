/* _padInitSioMode - Sony library function (LIBPAD). */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
typedef struct { volatile u8 data; u8 p1[3]; volatile u16 stat; u16 p6; volatile u16 mode; volatile u16 ctrl; u16 pC; volatile u16 baud; } Sio;
typedef struct Pad { u8 p0[0xC]; struct Pad *next; u8 p10[0x27]; u8 f37; u8 p38[0x18]; u8 f50; u8 p51[0x97]; u8 fE8; u8 pE9[7]; } Pad;
extern void (*D_80049F34)(Pad *);
extern void (*D_80049F38)(Pad *);
extern s32 D_80049F54;
extern s32 D_80049F6C[];
extern volatile s32 *D_80049F88;
extern Sio *D_80049F8C;
s32 _padClrIntSio0(void);
void _padWaitRXready(void);
void _padSetRC2wait(s32);
s32 _padChkRC2wait(void);

s32 _padInitSioMode(Pad *arg0) { s32 m; s32 n, r; s32 *q;
    D_80049F8C->ctrl = 0x40;
    D_80049F8C->ctrl = 0;
    D_80049F8C->mode = 0xD;
    D_80049F8C->baud = 0x88;
    m = 0x91; if (arg0->fE8 == 8) m = 0x50; _padSetRC2wait(m);
D_80049F8C->ctrl = D_80049F54 ? 0x3003 : 0x1003; if (D_80049F6C[D_80049F54] >= 0) { while (D_80049F6C[D_80049F54] > 0) { D_80049F34(&arg0->next[--D_80049F6C[D_80049F54]]); } if (D_80049F6C[D_80049F54] == 0) { D_80049F6C[D_80049F54] = -1; D_80049F34(arg0); D_80049F38(arg0); } }
    if (D_80049F8C->stat & 0x200) {
        D_80049F8C->ctrl |= 0x10;
        if (D_80049F8C->stat & 0x200) {
            while (_padChkRC2wait() == 0) {
            }
            D_80049F8C->data = 1;
            _padSetRC2wait(0x7D0);
            if (_padClrIntSio0() == 0) {
                return 0;
            }
            _padWaitRXready();
            D_80049F8C->data;
            _padSetRC2wait(0x1AE);
            while (!(*D_80049F88 & 0x80)) {
                if (_padChkRC2wait() != 0) {
                    return 0;
                }
            }
            D_80049F8C->data = 0x42;
            _padSetRC2wait(0x3C);
            if (_padClrIntSio0() == 0) {
                return 0;
            }
            _padWaitRXready();
            D_80049F8C->data;
            _padSetRC2wait(0x1AE);
            while (!(*D_80049F88 & 0x80)) {
                if (_padChkRC2wait() != 0) {
                    return 0;
                }
            }
            D_80049F8C->data = 1;
            _padSetRC2wait(0x3C);
            if (_padClrIntSio0() == 0) {
                return 0;
            }
            _padWaitRXready();
            D_80049F8C->data;
            return 0;
        }
        *D_80049F88 = -0x81;
    }
if (arg0 == (Pad *)0) m = 0; if (arg0 == (Pad *)4) m = 0; if (arg0 == (Pad *)8) m = 0; if (arg0 == (Pad *)12) m = 0; if (arg0 == (Pad *)16) m = 0; if (arg0 == (Pad *)20) m = 0; if (arg0 == (Pad *)24) m = 0; if (arg0 == (Pad *)28) m = 0; if (arg0->f50 && arg0->f37) return 0; return 1; }