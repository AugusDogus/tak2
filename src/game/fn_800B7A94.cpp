// ppcdiff-run: --sane PPC_POKE=a1+0x898=1
// ppcdiff-run: --sane PPC_POKE=a1+0x898=0,a1+0x928=5
// ppcdiff-run: --sane PPC_POKE=a1+0x898=0,a1+0x928=1 PPC_RET=fn_8002F420=0
// ppcdiff-run: --sane PPC_POKE=a1+0x898=0,a1+0x928=0x10,a1+0x824=0 PPC_RET=fn_8002F420=1
// ppcdiff-run: --sane PPC_POKE=a1+0x898=0,a1+0x928=0x11,a1+0x824=1,a2+0x1c=0x32 PPC_RET=fn_8002F420=1,fn_800B6218=1
// ppcdiff-run: --sane PPC_POKE=a1+0x898=0,a1+0x928=0x19,a1+0x824=1,a2+0x1c=0x32 PPC_RET=fn_8002F420=1,fn_800B6218=0
// ppcdiff-run: --sane PPC_POKE=a1+0x898=0,a1+0x928=0x19,a1+0x824=1,a2+0x1c=0x32,a1+0x94c=0 PPC_RET=fn_8002F420=1,fn_800B6218=0
// ppcdiff-run: --sane PPC_POKE=a1+0x898=0,a1+0x928=1,a1+0x824=1,a2+0x1c=0x31 PPC_RET=fn_8002F420=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
int fn_8002F420(void*, void*);           // object matches the find request
void fn_800B607C(char*);                 // drop the carried thing
int fn_800B6218(char*);
void fn_800B65C8(char*, int);            // set state
void fn_802A1494(void*);
}
// Area-damage hit on the creature (s) from the request req (position +0, kind +0x1c, result +0x20): ignored while
// carried (+0x898), dead (states 5 / 6), outside the request, or stunned (states 0x10 / 0x11) in stance 0. The hit
// record is filled as a hazard hit (strength 2 for kind 0x32, else 4 with +0x830 cleared) and the creature goes to
// state 4; a kind-0x32 hit also drops what it carries and detaches its rider (+0x94c) in state 0x19. Returns 1.
// The second test of each pair goes through an inline so that g++ does not fold the adjacent equalities into a range check.
static inline void Hit(char* s, char* req, S32 strength)
{
    F(Vec3f, s, 0xa54) = F(Vec3f, req, 0);
    F(S32, s, 0xa3c) = 1;
    F(S32, s, 0xa50) = F(S32, req, 0x1c);
    F(S32, s, 0xa4c) = strength;
    F(S32, s, 0xa40) = 0;
    F(S32, s, 0xa44) = 0;
    F(S32, s, 0xa38) = 0;
}
static inline S32 State(char* s) { return F(S32, s, 0x928); }
extern "C" int fn_800B7A94(char* s, char* req)
{
    if (F(S32, s, 0x898) != 0) return 1;
    if (F(S32, s, 0x928) == 5 || State(s) == 6) return 1;
    if (fn_8002F420(req, s) == 0) return 1;
    if (F(S32, s, 0x824) == 0 && (F(S32, s, 0x928) == 0x10 || State(s) == 0x11)) return 1;
    F(S32, req, 0x20) = 0;
    if (F(S32, req, 0x1c) == 0x32) {
        Hit(s, req, 2);
        if (fn_800B6218(s) != 0) fn_800B607C(s);
        if (F(S32, s, 0x928) == 0x19 && F(GP(void), s, 0x94c) != 0) fn_802A1494(F(GP(void), s, 0x94c));
        fn_800B65C8(s, 4);
    } else {
        F(F32, s, 0x830) = 0.0f;
        Hit(s, req, 4);
        fn_800B65C8(s, 4);
    }
    return 1;
}
