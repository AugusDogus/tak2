// ppcdiff-plain: off the instance list header is random memory; the runs set it
// ppcdiff-run: --sane PPC_POKE=0x803C6098=0x92100000,0x803C609C=2,0x803C60A0=8,0x803C60A4=4,0x803C60A8=1 PPC_RET=fn_801CD9DC=0x92300000
// ppcdiff-run: --sane PPC_POKE=0x803C6098=0x92100000,0x803C609C=4,0x803C60A0=4,0x803C60A4=4,0x803C60A8=1 PPC_RET=fn_801CD9DC=0
// ppcdiff-run: --sane PPC_POKE=0x803C6098=0x92100000,0x803C609C=4,0x803C60A0=4,0x803C60A4=4,0x803C60A8=0 PPC_RET=fn_801CD9DC=0
// ppcdiff-run: --sane PPC_POKE=0x803C6098=0,0x803C609C=0,0x803C60A0=0,0x803C60A4=4,0x803C60A8=1 PPC_RET=fn_801CD9DC=0x92300000
// ppcdiff-run: --sane PPC_POKE=0x803C6098=0x92100000,0x803C609C=4,0x803C60A0=4,0x803C60A4=4,0x803C60A8=1 PPC_RET=fn_801CD9DC=0x92300000,fn_801BB95C=0
#include "port/types.h"
#include "game/array.h"
extern "C" {
extern GP(char) lbl_804056D4;                      // parameter database
extern char lbl_80366A48[], lbl_80366A28[], lbl_80366958[], lbl_80366AF0[];   // vtables of this class
extern char lbl_80366630[];                        // vtable of its parameter set
extern char lbl_8035D698[], lbl_80354BE8[];        // parameter set name and file
char* fn_80092A8C(void*);                          // base constructor
int fn_800DA920(char*, char*, char*);
int fn_80169070(char*);
int fn_801C9E10(char*, char*);
char* fn_801CD9DC(void*, const char*, int);        // find a parameter set
void* fn_801CDA84(void*, void*);                   // add a parameter set
void* fn_801CDA94(void*);                          // parameter set base constructor
void fn_801CDB30(void*, const char*, const char*);
}
struct ParamSet {
    char p0[0x18];
    GP(char) vt;
    char p1[0x68 - 0x1c];
    ParamSet() { fn_801CDA94(this); vt = lbl_80366630; }
};
struct Tracker {
    S32 f0, f4, f8;
    F32 fc;
};
struct Swarm {
    char p0[0x30];
    GP(char) vt30;
    char p1[0x190 - 0x34];
    GP(char) vt190;
    char p2[0x1ac - 0x194];
    GP(char) vt1ac;
    char p3[0x4ac - 0x1b0];
    GP(char) vt4ac;
    char p4[0x7c8 - 0x4b0];
    char brain[0x8ec - 0x7c8];
    Tracker tracker;        // +0x8ec
    char p5[0x9a0 - 0x8fc];
    S32 f9a0, f9a4;
    GP(char) params;        // +0x9a8
    char listener[0x20];    // +0x9ac
    S32 f9cc;
};
extern "C" Array<GP(char)> lbl_803C6098;           // live instances
static inline char* FindOrCreate(char* db, const char* name, const char* type) {
    char* s = fn_801CD9DC(db, name, 0x44);
    if (!s) {
        s = (char*)new ParamSet;
        fn_801CDB30(s, name, type);
        fn_801CDA84(db, s);
    }
    return s;
}
// Constructor of a creature class: base part, vtables, the brain at +0x7c8 (with the tracker +0x8ec), the
// listener +0x9ac, the tracker initialised (+8 = 1, +0xc = 2.1); the instance is appended to the class's live
// list; the class's parameter set is looked up in the database (created and registered on first use) and its
// values (+0x24) kept in +0x9a8. Returns the object.
extern "C" Swarm* fn_800DF6B8(Swarm* s)
{
    fn_80092A8C(s);
    s->vt190 = lbl_80366A48;
    s->vt1ac = lbl_80366A28;
    s->vt4ac = lbl_80366958;
    s->vt30 = lbl_80366AF0;
    fn_800DA920(s->brain, (char*)s, (char*)&s->tracker);
    fn_801C9E10(s->listener, (char*)s);
    Tracker* t = &s->tracker;
    fn_80169070((char*)t);
    t->f8 = 1;
    t->f4 = 0;
    t->fc = 2.1f;
    char* self = (char*)s;
    lbl_803C6098.Add(self);
    s->params = FindOrCreate(lbl_804056D4, lbl_8035D698, lbl_80354BE8) + 0x24;
    s->f9cc = 0;
    s->f9a0 = 0;
    s->f9a4 = 0;
    return s;
}
