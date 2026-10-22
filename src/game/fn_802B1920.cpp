#include "port/types.h"
struct State { S32 dirty; S32 value; S32 locked; };
extern "C" {
extern State lbl_803DAA44[31];           // render state entries
extern S32 lbl_80405848;                 // flush pending
extern S32 lbl_803D6BE8[];
void fn_802B1C94(void);                  // flush
void fn_802BAEFC(void);
void fn_802BB62C(int);
int fn_8029ACA4(void);
void fn_802B6F48(int, int);
void fn_802BB4E8(int);
void fn_802BB510(int);
void fn_802BB3A4(int);
void fn_802BB464(int);
void fn_802BB490(int);
void fn_802BB53C(int);
void fn_802BB568(int);
void fn_802BB37C(int);
void fn_802BB658(int);
void fn_802BB6DC(int);
void fn_802BB684(int);
void fn_802BB6B0(int);
void fn_802BB708(int);
void fn_802BB590(int);
void fn_802BB734(int);
void fn_802BB78C(int);
void fn_802BB760(int);
void fn_802B2120(int);
void fn_802BB7B8(int);
void fn_802BB4BC(int);
void fn_802BB854(int);
void fn_802BB8B0(int);
void fn_802BB908(int);
void fn_802BB940(int);
void fn_802BBA40(int);
void fn_802BBA68(int);
void fn_802BB828(int);
void fn_802BB9C0(int);
}
// Apply render state entry id = v through its handler unless locked or already clean with v.
extern "C" void fn_802B1920(int id, int v)
{
    State* s = &lbl_803DAA44[id];
    if (s->locked) return;
    if (s->value == v && !s->dirty) return;
    if (lbl_80405848) fn_802B1C94();
    switch (id) {
    case 0x0: fn_802BB4E8(v); break;
    case 0x1: fn_802BB510(v); break;
    case 0x3: fn_802BB3A4(v); break;
    case 0x4: fn_802BB464(v); break;
    case 0x5: fn_802BB490(v); break;
    case 0x2: fn_802BB53C(v); break;
    case 0x16: fn_802BB568(v); break;
    case 0x15: fn_802BB37C(v); break;
    case 0x18: fn_802BAEFC(); break;
    case 9:
        if (lbl_803D6BE8[0] == 0 && v == 1) break;
        fn_802BB62C(v);
        if (fn_8029ACA4()) fn_802B6F48(fn_8029ACA4(), v == 1);
        break;
    case 0xa: fn_802BB658(v); break;
    case 0xb: fn_802BB6DC(v); break;
    case 0xc: fn_802BB684(v); break;
    case 0xd: fn_802BB6B0(v); break;
    case 0xe: fn_802BB708(v); break;
    case 0x10: fn_802BB590(v); break;
    case 0x11: fn_802BB734(v); break;
    case 0x13: fn_802BB78C(v); break;
    case 0x12: fn_802BB760(v); break;
    case 0x14: fn_802B2120(v); break;
    case 0x17: fn_802BB7B8(v); break;
    case 0x6: fn_802BB4BC(v); break;
    case 0x7: fn_802BB854(v); break;
    case 0x8: fn_802BB8B0(v); break;
    case 0x19: fn_802BB908(v); break;
    case 0x1a: fn_802BB940(v); break;
    case 0x1b: fn_802BBA40(v); break;
    case 0x1c: fn_802BBA68(v); break;
    case 0x1d: fn_802BB828(v); break;
    case 0x1e: fn_802BB9C0(v); break;
    case 0xf: break;
    default: break;
    }
}
