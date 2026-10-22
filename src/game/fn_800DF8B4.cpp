// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x803C6098=0x92100000,0x803C609C=3,0x803C60A8=1,0x92100000=0x92200000,0x92100004=0x92000000,0x92100008=0x92300000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x803C6098=0x92100000,0x803C609C=2,0x803C60A8=0,0x92100000=0x92200000,0x92100004=0x92000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x803C6098=0x92100000,0x803C609C=2,0x92100000=0x92200000,0x92100004=0x92300000
// ppcdiff-run: --sane PPC_POKE=0x803C609C=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a1=0x92000000 PPC_POKE=0x803C6098=0x92100000,0x803C609C=3,0x803C60A8=1,0x92100000=0x92000000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
void fn_801C9E40(void*, int);            // member destructor
void fn_80092C0C(char*, int);            // base destructor
void* memset(void*, int, unsigned int);
void* memmove(void*, const void*, unsigned int);
extern char lbl_80366AF0[], lbl_80366A48[], lbl_80366A28[], lbl_80366958[];   // vtables of the swarm class and its bases
}
struct PtrArray {
    GP(GP(char)) data;
    GP(char)& operator[](S32 i) { return data[i]; }
    S32 count, cap, grow, clearOnFree;
    void Remove(S32 i) {
        if (i < 0) i = count - 1;
        else if (i >= count) return;
        GP(GP(char)) at = data + i;
        S32 next = i + 1;
        S32 tail = count - next;
        if (tail > 0) memmove(at, at + 1, tail * 4);
        count = count - 1;
        if (clearOnFree) memset(data + count, 0, 4);
    }
};
extern PtrArray lbl_803C6098;            // all swarms
// The list is indexed through an inline operator[] (base register first in the lwzx, as in the original).
// Swarm destructor: vtables of the four bases, removal from the swarm list, the member at +0x9ac and the base.
extern "C" void fn_800DF8B4(char* o, int flag)
{
    F(GP(char), o, 0x190) = lbl_80366A48;
    F(GP(char), o, 0x1ac) = lbl_80366A28;
    F(GP(char), o, 0x4ac) = lbl_80366958;
    F(GP(char), o, 0x30) = lbl_80366AF0;
    for (S32 i = 0; i < lbl_803C6098.count; i++) {
        if (lbl_803C6098[i] == o) {
            lbl_803C6098.Remove(i);
            break;
        }
    }
    fn_801C9E40(o + 0x9ac, 2);
    fn_80092C0C(o, flag);
}
