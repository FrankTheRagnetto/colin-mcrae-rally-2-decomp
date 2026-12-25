/* car_set_glass_state - Changes the look of one window or lamp of a car: intact, cracked or broken. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
typedef struct { u8 pad[0xABA]; s8 id; } Car;
typedef struct { u8 pad[0x24]; u16 q; } Vtx;
typedef struct { s32 f0; u16 *v; } Prim;
typedef struct { u8 pad[0x10]; Prim *p; } Model;
typedef struct { u8 pad[0x24]; Model *m; u8 p28[0x19]; u8 on; } Obj;
typedef struct { u16 pad[7]; u16 a[3]; u16 b[2]; u16 c[2]; } Uv;
extern Obj *D_800D8F50[];
extern Uv *D_800D8F70[];

void car_set_glass_state(Car *arg0, s32 arg1, u8 arg2) {
    Prim *p;
    u16 a, b, c;

    if (D_800D8F50[arg0->id]->m != 0 && D_800D8F50[arg0->id]->on != 0) {
        p = D_800D8F50[arg0->id]->m->p;
        switch (arg1) {
        case 0:
        default:
            a = D_800D8F70[arg0->id]->a[0];
            c = D_800D8F70[arg0->id]->c[0];
            b = D_800D8F70[arg0->id]->b[0];
            break;
        case 1:
            a = D_800D8F70[arg0->id]->a[1];
            c = D_800D8F70[arg0->id]->c[1];
            b = D_800D8F70[arg0->id]->b[1];
            break;
        case 2:
            a = D_800D8F70[arg0->id]->a[2];
            c = D_800D8F70[arg0->id]->c[1];
            b = D_800D8F70[arg0->id]->b[1];
            break;
        }
        switch (arg2) {
        case 0:
            p->v[0x19] = a;
            break;
        case 1:
            p->v[0x13] = a;
            break;
        case 2:
            p->v[0x15] = a;
            break;
        case 3:
            p->v[0x17] = a;
            break;
        case 4:
            p->v[0x23] = c;
            p->v[0x25] = c;
            break;
        case 5:
            p->v[0x27] = c;
            p->v[0x29] = c;
            break;
        case 6:
            p->v[0x1B] = b;
            p->v[0x1D] = b;
            break;
        case 7:
            p->v[0x1F] = b;
            p->v[0x21] = b;
            break;
        }
    }
}
