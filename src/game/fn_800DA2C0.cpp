// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000004=0x92100000,0x92000008=2,0x9200000c=8,0x92000010=4,0x92000014=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000004=0x92100000,0x92000008=4,0x9200000c=4,0x92000010=4,0x92000014=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000004=0x92100000,0x92000008=4,0x9200000c=4,0x92000010=4,0x92000014=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000004=0,0x92000008=0,0x9200000c=0,0x92000010=4,0x92000014=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000004=0x92100000,0x92000008=4,0x9200000c=4,0x92000010=4,0x92000014=1 PPC_RET=fn_801BB95C=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000004=0,0x92000008=1,0x9200000c=1,0x92000010=4,0x92000014=1 PPC_RET=fn_801BB95C=0
// ppcdiff-plain: off the member list header is random memory; the runs set it
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_803D527C;                 // game time
void* fn_801BB95C(int);                  // new[]
void fn_801BB9E0(void*);                 // delete
void* memcpy(void*, const void*, unsigned);
void* memset(void*, int, unsigned);
void* memmove(void*, const void*, unsigned);
}
struct Member { GP(char) who; S32 state; S32 phase; S32 slot; F32 since; F32 until; };   // 0x18 bytes
// Adds a creature (m) to a group (g): a member record (creature, its state +0x928 and phase +0x934, slot -1, the
// current time, -1) is appended to the list at +4 (data, count, capacity, growth, zero-fill), which grows by its
// step when full; the group's position sum (+0x5c) becomes the creature's position for the first member and
// accumulates it otherwise.
extern "C" void fn_800DA2C0(char* g, char* m)
{
    Member e;
    e.who = m;
    e.state = F(S32, m, 0x928);
    e.phase = F(S32, m, 0x934);
    e.slot = -1;
    e.since = lbl_803D527C;
    e.until = -1.0f;
    char* arr = g + 4;
    S32 idx = F(S32, arr, 4);
    bool add = true;
    if (idx == F(S32, arr, 8)) {
        S32 newBytes = (idx + F(S32, arr, 0xc)) * 0x18;
        char* nd = (char*)fn_801BB95C(newBytes);
        if (nd == 0) {
            add = false;
        } else {
            if (F(GP(char), arr, 0) != 0) {
                memcpy(nd, F(GP(char), arr, 0), (unsigned)(idx * 0x18));
                if (F(GP(char), arr, 0) != 0) fn_801BB9E0(F(GP(char), arr, 0));
            }
            S32 zero = F(S32, arr, 0x10);
            F(GP(char), arr, 0) = nd;
            F(S32, arr, 8) = F(S32, arr, 8) + F(S32, arr, 0xc);
            if (zero != 0) memset(nd + idx * 0x18, 0, (unsigned)(newBytes - idx * 0x18));
        }
    }
    if (add) {
        char* d = F(GP(char), arr, 0);
        S32 tail = F(S32, arr, 4) - idx;
        if (tail != 0) memmove(d + idx * 0x18 + 0x18, d + idx * 0x18, (unsigned)(tail * 0x18));
        *(Member*)(d + idx * 0x18) = e;
        F(S32, arr, 4) = F(S32, arr, 4) + 1;
    }
    if (F(S32, g, 8) == 1) {
        F(Vec3f, g, 0x5c) = F(Vec3f, m, 0x34);
    } else {
        F(F32, g, 0x5c) += F(F32, m, 0x34);
        F(F32, g, 0x60) += F(F32, m, 0x38);
        F(F32, g, 0x64) += F(F32, m, 0x3c);
    }
}
