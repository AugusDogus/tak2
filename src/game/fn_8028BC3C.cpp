#include "port/types.h"
extern "C" void* memset(void*, int, unsigned);
extern "C" {
float fn_8018D424(float);                // sinf
float fn_8018D25C(float);                // cosf
}
struct Name13 { char c[13]; };
struct Mtx {
    F32 m[16];
    void SetRotY(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s; m[3] = 0.0f;
        m[4] = 0.0f; m[5] = 1.0f; m[6] = 0.0f; m[7] = 0.0f;
        m[8] = s; m[9] = 0.0f; m[10] = c; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    }
};
struct Inst {
    char pad0[8];
    unsigned char b8;                    // +0x08
    char pad9[0x18 - 9];
    Mtx m;                               // +0x18 transform (Y rotation by pi)
    char pad58[0x94 - 0x58];
    F32 f94;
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
extern const F32 lbl_80406F68;         // pi
extern Name13 lbl_80383AAC[];            // "InstancePool"
char* fn_801BA0CC(int, int);             // aligned heap allocation
void fn_801BBAB8(List*, int);            // list ctor
void fn_801BBACC(List*, Inst*, int, int);   // chain array elements into list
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
        memset((char*)p + 8, 0, 0xb0);
        memset((char*)p + 0xb8, 0, 0x40);
        p->buf = (char*)p + 0xb8;
        p->b8 = 0;
        p->name = lbl_80383AAC[0];
        p->m.SetRotY(lbl_80406F68);
        p->f94 = 1.0f;
        p->wbc = 0;
        p->wc0 = 0;
    }
    return 1;
}
