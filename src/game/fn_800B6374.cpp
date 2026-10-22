// ppcdiff-run: --sane PPC_POKE=a1+0x858=0
// ppcdiff-run: --sane PPC_POKE=a1+0x858=3 PPC_RET=fn_800B6220=0x92000000
// ppcdiff-run: --sane PPC_POKE=a1+0x858=3,0x803C6080=0x92100000,0x803C6084=2,0x803C6088=4,0x803C608C=8,0x803C6090=1 PPC_RET=fn_800B6220=0,fn_801BB8D8=0x92200000,fn_800D7EB4=0x92300000
// ppcdiff-run: --sane PPC_POKE=a1+0x858=3,0x803C6080=0x92100000,0x803C6084=4,0x803C6088=4,0x803C608C=8,0x803C6090=1 PPC_RET=fn_800B6220=0,fn_801BB8D8=0x92200000,fn_800D7EB4=0x92300000,fn_801BB95C=0x92400000
// ppcdiff-run: --sane PPC_POKE=a1+0x858=3,0x803C6080=0,0x803C6084=0,0x803C6088=0,0x803C608C=8,0x803C6090=0 PPC_RET=fn_800B6220=0,fn_801BB8D8=0x92200000,fn_800D7EB4=0x92300000,fn_801BB95C=0x92400000
// ppcdiff-run: --sane PPC_POKE=a1+0x858=3,0x803C6080=0x92100000,0x803C6084=4,0x803C6088=4 PPC_RET=fn_800B6220=0,fn_801BB8D8=0x92200000,fn_800D7EB4=0x92300000,fn_801BB95C=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0x858=3,0x803C6080=0x92100000,0x803C6084=2,0x803C6088=4 PPC_RET=fn_800B6220=0,fn_801BB8D8=0x92200000,fn_800D7EB4=0x92300000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
struct Group;
Group* fn_800B6220(int);                       // find group by id
char* fn_800D7EB4(char* p, int a);             // group constructor (id)
void fn_800DA2C0(char* g, char* m);            // add a member to the group
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned int);
}
struct GroupList {
    GP(GP(char)) data;
    S32 count, cap, grow, clearOnFree;
    void Insert(int i, char* const& v) {
        if (count == cap) {
            int oldSize = count * sizeof(GP(char));
            int newSize = (count + grow) * sizeof(GP(char));
            GP(char)* nd = (GP(char)*)new char[newSize];
            if (!nd) return;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data) delete data;
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        GP(char)* d = data;
        GP(char)* at = d + i;
        int tail = count - i;
        if (tail) memmove(at + 1, at, tail * sizeof(GP(char)));
        d[i] = v;
        count++;
    }
    void Add(char* const& v) { Insert(count, v); }
};
extern GroupList lbl_803C6080;                 // all groups
struct GroupMem { char b[0x5500]; };           // storage of a group
// Joins the creature to its group (+0x858 id): an existing group is looked up, otherwise a new 0x5500-byte group is
// built and appended to the group list; the group pointer is kept at +0xa7c and the creature added as a member.
extern "C" void fn_800B6374(char* o)
{
    if (F(S32, o, 0x858) == 0) return;
    F(GP(Group), o, 0xa7c) = fn_800B6220(F(S32, o, 0x858));
    if (F(GP(char), o, 0xa7c) == 0) {
        F(GP(char), o, 0xa7c) = fn_800D7EB4((char*)new GroupMem, F(S32, o, 0x858));
        lbl_803C6080.Add(F(GP(char), o, 0xa7c));
    }
    fn_800DA2C0(F(GP(char), o, 0xa7c), o);
}
