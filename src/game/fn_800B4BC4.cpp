// ppcdiff-run: --sane PPC_POKE=a1+0x8f0=0,a1+0xa50=0x54,a1+0x928=1,a1+0x878=1,a1+0x898=1
// ppcdiff-run: --sane PPC_POKE=a1+0x8f0=0,a1+0xa50=0x54,a1+0x928=1,a1+0x878=0
// ppcdiff-run: --sane PPC_POKE=a1+0x8f0=0,a1+0xa50=0x54,a1+0x928=5 PPC_RET=fn_800B6DB0=1
// ppcdiff-run: --sane PPC_POKE=a1+0x8f0=0,a1+0xa50=0x54,a1+0x928=6 PPC_RET=fn_800B6DB0=0,fn_800B6F84=1
// ppcdiff-run: --sane PPC_POKE=a1+0x8f0=0,a1+0xa50=1,a2+0=0x100,0x803C5E8C=0x100,0x803C5E90=0xff00 PPC_RET=fn_800B6DB0=0,fn_800B6F84=0,fn_800B783C=1
// ppcdiff-run: --sane PPC_POKE=a1+0x8f0=0,a1+0xa50=1,a2+0=0x100,0x803C5E8C=0x100,0x803C5E90=0xff00,0x803C5D5C=0x200,0x803C5D60=0xff00 PPC_RET=fn_800B6DB0=0,fn_800B6F84=0,fn_800B783C=0,fn_800B6218=1,fn_800B773C=1
// ppcdiff-run: --sane PPC_POKE=a1+0x8f0=0,a1+0xa50=1,a2+0=0x200,0x803C5E8C=0x100,0x803C5E90=0xff00,0x803C5D5C=0x200,0x803C5D60=0xff00 PPC_RET=fn_800B6DB0=0,fn_800B6F84=0,fn_800B7044=1
// ppcdiff-run: --sane PPC_POKE=a1+0x8f0=0,a1+0xa50=1,a2+0=0x200,0x803C5E8C=0x100,0x803C5E90=0xff00,0x803C5D5C=0x200,0x803C5D60=0xff00,a1+0x824=9,a1+0x960=1 PPC_RET=fn_800B6DB0=0,fn_800B6F84=0,fn_800B7044=0,fn_800B6218=1,fn_800B773C=0,fn_800B7120=0
// ppcdiff-run: --sane PPC_POKE=a1+0x8f0=0,a1+0xa50=1,a2+0=0x300,0x803C5E8C=0x100,0x803C5E90=0xff00,0x803C5D5C=0x200,0x803C5D60=0xff00,a1+0x824=9,a1+0x908=0x92000000,0x92005bf8=0x92100000,0x921001b8=0xc,a1+0x960=0 PPC_RET=fn_800B6DB0=0,fn_800B6F84=0,fn_800B6218=0,fn_800B7120=0
// ppcdiff-run: --sane PPC_POKE=a1+0x8f0=0,a1+0xa50=1,a2+0=0x300,0x803C5E8C=0x100,0x803C5E90=0xff00,0x803C5D5C=0x200,0x803C5D60=0xff00,a1+0x824=2 PPC_RET=fn_800B6DB0=0,fn_800B6F84=0,fn_800B6218=0,fn_800B7120=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
struct TypeId { U32 value, mask; };
extern TypeId lbl_803C5E8C[];              // class id / mask
extern TypeId lbl_803C5D5C[];              // class id / mask (hazard)
void fn_800B5FAC(char*);
int fn_800B6218(char*);
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
void fn_800B6A34(char*, int);
void fn_800B6BC8(char* s, char* from, Vec3f* at, Vec3f* dir, char* kind);
int fn_800B6DB0(char*);
int fn_800B6F84(char*);
int fn_800B7044(char*);
int fn_800B7120(char* p);
int fn_800B773C(char*, Vec3f*, Vec3f*);
int fn_800B783C(char*, char*);
}
// Hit handler of the creature (s): records the hit, then (unless dead, +0x8f0) picks the reaction. Hit kind 0x54
// outside states 5 / 6 puts it into state 5 (dropping what it carries) and sets flag 2 of +0x974. Otherwise the
// special reactions are tried in order (block, dodge, attacker-class and hazard handlers, parry), and if none
// takes it and it is not immune the creature lets go (state 9), is hurt and goes to state 4 / action 0.
// Always returns 1.
static inline int IsType(char* o, TypeId* t) { return (F(U32, o, 0) & t->mask) == t->value; }
extern "C" int fn_800B4BC4(char* s, char* from, char* kind, Vec3f* dir, Vec3f* at)
{
    Vec3f unused;
    fn_800B6BC8(s, from, at, dir, kind);
    if (F(S32, s, 0x8f0) != 0) return 1;
    if (F(S32, s, 0xa50) == 0x54 && F(S32, s, 0x928) != 5 && F(S32, s, 0x928) != 6) {
        if (F(S32, s, 0x878) != 0 && F(S32, s, 0x898) != 0) fn_800B6A34(s, 0);
        F(F32, s, 0x830) = 0.0f;
        fn_800B65C8(s, 5);
        F(U32, s, 0x974) |= 2;
        return 1;
    }
    if (fn_800B6DB0(s) != 0) return 1;
    if (fn_800B6F84(s) != 0) return 1;
    if (IsType(from, lbl_803C5E8C)) {
        if (fn_800B783C(s, from) != 0) return 1;
    }
    if (IsType(from, lbl_803C5D5C)) {
        if (fn_800B7044(s) != 0) return 1;
    }
    if (fn_800B6218(s) != 0) {
        if (fn_800B773C(s, dir, at) != 0) return 1;
    }
    if (fn_800B7120(s) != 0) return 1;
    if (F(S32, s, 0x824) == 9 && F(S32, F(GP(char), F(GP(char), s, 0x908), 0x5bf8), 0x1b8) != 0xc) fn_800B6A34(s, 2);
    fn_800B5FAC(s);
    if (F(S32, s, 0x960) != 0) F(S32, s, 0x960) = 0;
    fn_800B65C8(s, 4);
    fn_800B6808(s, 0);
    return 1;
}
