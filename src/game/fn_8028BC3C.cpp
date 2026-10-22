#include "port/types.h"
extern "C" void memset(void*, int, int);
struct Name13 { char c[13]; };
struct Inst {
    char pad0[8];
    unsigned char b8;                    // +0x08
    char pad9[0x18 - 9];
    F32 m[32];                         // +0x18 transform (Y rotation by pi), +0x94 = m[31]
    char pad98[0x9c - 0x98];
    GP(char) buf;                           // +0x9c -> +0xb8
    char padA0[0xbc - 0xa0];
    S32 wbc, wc0;                        // +0xbc
    char padC4[0xd8 - 0xc4];
    Name13 name;                         // +0xd8
    char rest[0xf8 - 0xe5];
};
struct List { GP(Inst) head; GP(Inst) tail; S32 count; };
struct Mgr { S32 count; GP(Inst) records; List free; List used; };   // 0x20
extern "C" {
extern Mgr lbl_803D6F24;
extern const F32 lbl_80383ABC[];       // 0.0
extern const F32 lbl_80383AC0[];       // 1.0
extern const F32 lbl_80406F68;         // pi
extern Name13 lbl_80383AAC[];            // "InstancePool"
char* fn_801BA0CC(int, int);             // aligned heap allocation
void fn_801BBAB8(List*, int);            // list ctor
void fn_801BBACC(List*, Inst*, int, int);   // chain array elements into list
float fn_8018D424(float);                // sinf
float fn_8018D25C(float);                // cosf
}
// Init: n instances (0xf8 bytes) on the free list, each cleared, named and rotated by pi about y.
extern "C" int fn_8028BC3C(int n)
{
    memset(&lbl_803D6F24, 0, 0x20);
    if (!n) return 1;
    lbl_803D6F24.count = n;
    lbl_803D6F24.records = (Inst*)fn_801BA0CC(n * 0xf8, 8);
    fn_801BBAB8(&lbl_803D6F24.free, 0);
    fn_801BBACC(&lbl_803D6F24.free, lbl_803D6F24.records, lbl_803D6F24.count, 0xf8);
    fn_801BBAB8(&lbl_803D6F24.used, 0);
    Inst* p = lbl_803D6F24.records;
    for (int i = 0; i < lbl_803D6F24.count; i++, p++) {
        float zero = lbl_80383ABC[0], one = lbl_80383AC0[0], a = lbl_80406F68;
        memset((char*)p + 8, 0, 0xb0);
        memset((char*)p + 0xb8, 0, 0x40);
        p->buf = (char*)p + 0xb8;
        p->b8 = 0;
        p->name = lbl_80383AAC[0];
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        F32* m = p->m;
        m[8] = s; m[10] = c; m[2] = -s; m[0] = c;
        m[1] = zero; m[3] = zero; m[4] = zero; m[5] = one; m[6] = zero; m[7] = zero;
        m[9] = zero; m[11] = zero; m[12] = zero; m[13] = zero; m[14] = zero; m[15] = one;
        m[31] = one;
        p->wbc = 0;
        p->wc0 = 0;
    }
    return 1;
}
