// ppcdiff-plain: off the instance list header is random memory; the runs set it
// ppcdiff-run: --sane PPC_POKE=0x803C6098=0x92100000,0x803C609C=2,0x803C60A0=8,0x803C60A4=4,0x803C60A8=1 PPC_RET=fn_801CD9DC=0x92300000
// ppcdiff-run: --sane PPC_POKE=0x803C6098=0x92100000,0x803C609C=4,0x803C60A0=4,0x803C60A4=4,0x803C60A8=1 PPC_RET=fn_801CD9DC=0
// ppcdiff-run: --sane PPC_POKE=0x803C6098=0x92100000,0x803C609C=4,0x803C60A0=4,0x803C60A4=4,0x803C60A8=0 PPC_RET=fn_801CD9DC=0
// ppcdiff-run: --sane PPC_POKE=0x803C6098=0,0x803C609C=0,0x803C60A0=0,0x803C60A4=4,0x803C60A8=1 PPC_RET=fn_801CD9DC=0x92300000
// ppcdiff-run: --sane PPC_POKE=0x803C6098=0x92100000,0x803C609C=4,0x803C60A0=4,0x803C60A4=4,0x803C60A8=1 PPC_RET=fn_801CD9DC=0x92300000,fn_801BB95C=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_803C6098[];              // list of live instances (data, count, capacity, growth, zero-fill)
extern char* lbl_804056D4;               // parameter database
extern char lbl_80366A48[], lbl_80366A28[], lbl_80366958[], lbl_80366AF0[];   // vtables of this class
extern char lbl_80366630[];              // vtable of its parameter set
extern char lbl_8035D698[], lbl_80354BE8[];     // parameter set name and file
char* fn_80092A8C(void*);                // base constructor
void fn_800DA920(char*, char*, char*);
void fn_80169070(char*);
void* fn_801BB8D8(int);                  // new
void* fn_801BB95C(int);                  // new[]
void fn_801BB9E0(void*);                 // delete
void fn_801C9E10(char*, char*);
char* fn_801CD9DC(void*, const char*, int);     // find a parameter set
void fn_801CDA84(void*, void*);          // add a parameter set
void fn_801CDA94(void*);                 // parameter set base constructor
void fn_801CDB30(void*, const char*, const char*);
void* memcpy(void*, const void*, unsigned);
void* memset(void*, int, unsigned);
void* memmove(void*, const void*, unsigned);
}
// Constructor of a creature class (s): base part, vtables, the brain at +0x7c8 (with the tracker +0x8ec), the
// listener +0x9ac, the tracker initialised (+8 = 1, +0xc = 2.1); the instance is appended to the class's live
// list (which grows by its step when full); the class's parameter set is looked up in the database (created
// and registered on first use) and its values (+0x24) kept in +0x9a8. Returns s.
extern "C" char* fn_800DF6B8(char* s)
{
    fn_80092A8C(s);
    F(GP(char), s, 0x190) = lbl_80366A48;
    F(GP(char), s, 0x1ac) = lbl_80366A28;
    F(GP(char), s, 0x4ac) = lbl_80366958;
    F(GP(char), s, 0x30) = lbl_80366AF0;
    char* t = s + 0x8ec;
    fn_800DA920(s + 0x7c8, s, t);
    fn_801C9E10(s + 0x9ac, s);
    fn_80169070(t);
    F(S32, t, 8) = 1;
    F(F32, t, 0xc) = 2.0999999046325684f;
    F(S32, t, 4) = 0;
    char* arr = lbl_803C6098;
    S32 idx = F(S32, arr, 4);
    bool add = true;
    if (idx == F(S32, arr, 8)) {
        S32 newBytes = (idx + F(S32, arr, 0xc)) * 4;
        char* nd = (char*)fn_801BB95C(newBytes);
        if (nd == 0) {
            add = false;
        } else {
            if (F(GP(char), arr, 0) != 0) {
                memcpy(nd, F(GP(char), arr, 0), (unsigned)(idx * 4));
                if (F(GP(char), arr, 0) != 0) fn_801BB9E0(F(GP(char), arr, 0));
            }
            S32 zero = F(S32, arr, 0x10);
            F(GP(char), arr, 0) = nd;
            F(S32, arr, 8) = F(S32, arr, 8) + F(S32, arr, 0xc);
            if (zero != 0) memset(nd + idx * 4, 0, (unsigned)(newBytes - idx * 4));
        }
    }
    if (add) {
        char* d = F(GP(char), arr, 0);
        S32 tail = F(S32, arr, 4) - idx;
        if (tail != 0) memmove(d + idx * 4 + 4, d + idx * 4, (unsigned)(tail * 4));
        F(GP(char), d, idx * 4) = s;
        F(S32, arr, 4) = F(S32, arr, 4) + 1;
    }
    char* db = lbl_804056D4;
    char* ps = fn_801CD9DC(db, lbl_8035D698, 0x44);
    if (ps == 0) {
        ps = (char*)fn_801BB8D8(0x68);
        fn_801CDA94(ps);
        F(GP(char), ps, 0x18) = lbl_80366630;
        fn_801CDB30(ps, lbl_8035D698, lbl_80354BE8);
        fn_801CDA84(db, ps);
    }
    F(GP(char), s, 0x9a8) = ps + 0x24;
    F(S32, s, 0x9a4) = 0;
    F(S32, s, 0x9cc) = 0;
    F(S32, s, 0x9a0) = 0;
    return s;
}
