// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1,a3=0x92700000 PPC_POKE=0x92005be0=0x92100000,0x92005be4=2,0x92005be8=8,0x92005bec=4,0x92005bf0=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1,a3=0x92700000 PPC_POKE=0x92005be0=0x92100000,0x92005be4=4,0x92005be8=4,0x92005bec=4,0x92005bf0=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1,a3=0x92700000 PPC_POKE=0x92005be0=0x92100000,0x92005be4=4,0x92005be8=4,0x92005bec=4,0x92005bf0=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1,a3=0x92700000 PPC_POKE=0x92005be0=0,0x92005be4=0,0x92005be8=0,0x92005bec=4,0x92005bf0=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1,a3=0x92700000 PPC_POKE=0x92005be0=0x92100000,0x92005be4=4,0x92005be8=4,0x92005bec=4,0x92005bf0=1 PPC_RET=fn_801BB95C=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1,a3=0x92700000 PPC_POKE=0x92005be0=0x92100000,0x92005be4=2,0x92005be8=8,0x92005bec=4,0x92005bf0=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0,a3=0x92700000 PPC_POKE=0x92005be0=0x92100000,0x92005be4=3,0x92005be8=8,0x92005bec=4,0x92005bf0=1,0x92100000=0x92200000,0x92100004=0x92210000,0x92100008=0x92220000,0x9220000c=0x92700000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0,a3=0x92700000 PPC_POKE=0x92005be0=0x92100000,0x92005be4=3,0x92005be8=8,0x92005bec=4,0x92005bf0=0,0x92100000=0x92200000,0x92100004=0x92210000,0x92100008=0x92220000,0x9221000c=0x92700000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0,a3=0x92700000 PPC_POKE=0x92005be0=0x92100000,0x92005be4=3,0x92005be8=8,0x92005bec=4,0x92005bf0=1,0x92100000=0x92200000,0x92100004=0x92210000,0x92100008=0x92220000,0x9222000c=0x92700000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0,a3=0x92700000 PPC_POKE=0x92005be0=0x92100000,0x92005be4=3,0x92005be8=8,0x92005bec=4,0x92005bf0=1,0x92100000=0x92200000,0x92100004=0x92210000,0x92100008=0x92220000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0,a3=0x92700000 PPC_POKE=0x92005be0=0x92100000,0x92005be4=0,0x92005be8=8,0x92005bec=4,0x92005bf0=1
// ppcdiff-plain: off the stack count is random memory; the runs set it
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
void* fn_801BB8D8(int);                  // new
void* fn_801BB95C(int);                  // new[]
void fn_801BB9E0(void*);                 // delete
void* memcpy(void*, const void*, unsigned);
void* memset(void*, int, unsigned);
void* memmove(void*, const void*, unsigned);
}
// Push (on != 0) or remove (on == 0) a camera override of `owner` on the player's override stack (+0x5be0: data,
// count, capacity, growth, zero-fill flag). A pushed entry holds -|a|, b, c and the owner; the array grows by its
// growth step when full (a failed allocation drops the push). Removing deletes the first entry of that owner.
extern "C" void fn_8010F578(char* pl, int on, char* owner, float a, float b, float c)
{
    char* arr = pl + 0x5be0;
    if (on != 0) {
        char* e = (char*)fn_801BB8D8(0x10);
        F(F32, e, 0) = a;
        if (!OLe(a, 0.0f)) F(F32, e, 0) = -a;
        F(GP(char), e, 0xc) = owner;
        F(F32, e, 4) = b;
        F(F32, e, 8) = c;
        S32 idx = F(S32, arr, 4);
        if (idx == F(S32, arr, 8)) {
            S32 newBytes = (idx + F(S32, arr, 0xc)) * 4;
            char* nd = (char*)fn_801BB95C(newBytes);
            if (nd == 0) return;
            if (F(GP(char), arr, 0) != 0) {
                memcpy(nd, F(GP(char), arr, 0), (unsigned)(idx * 4));
                if (F(GP(char), arr, 0) != 0) fn_801BB9E0(F(GP(char), arr, 0));
            }
            S32 zero = F(S32, arr, 0x10);
            F(GP(char), arr, 0) = nd;
            F(S32, arr, 8) = F(S32, arr, 8) + F(S32, arr, 0xc);
            if (zero != 0) memset(nd + idx * 4, 0, (unsigned)(newBytes - idx * 4));
        }
        char* d = F(GP(char), arr, 0);
        S32 tail = F(S32, arr, 4) - idx;
        if (tail != 0) memmove(d + idx * 4 + 4, d + idx * 4, (unsigned)(tail * 4));
        F(GP(char), d, idx * 4) = e;
        F(S32, arr, 4) = F(S32, arr, 4) + 1;
        return;
    }
    for (S32 i = 0; i < F(S32, arr, 4); i++) {
        char* e = F(GP(char), F(GP(char), arr, 0), i * 4);
        if (F(GP(char), e, 0xc) != owner) continue;
        S32 j = i;
        bool ok = true;
        if (i < 0) j = F(S32, arr, 4) - 1;
        else if (i >= F(S32, arr, 4)) ok = false;
        if (ok) {
            char* p = F(GP(char), arr, 0) + j * 4;
            S32 tail = F(S32, arr, 4) - (j + 1);
            if (tail > 0) memmove(p, p + 4, (unsigned)(tail * 4));
            S32 n = F(S32, arr, 4) - 1;
            F(S32, arr, 4) = n;
            if (F(S32, arr, 0x10) != 0) memset(F(GP(char), arr, 0) + n * 4, 0, 4);
        }
        fn_801BB9E0(e);
        return;
    }
}
