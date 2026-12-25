// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000004=0x92100000,0x92000008=2,0x9200000c=8,0x92000010=4,0x92000014=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000004=0x92100000,0x92000008=4,0x9200000c=4,0x92000010=4,0x92000014=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000004=0x92100000,0x92000008=4,0x9200000c=4,0x92000010=4,0x92000014=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000004=0,0x92000008=0,0x9200000c=0,0x92000010=4,0x92000014=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000004=0x92100000,0x92000008=4,0x9200000c=4,0x92000010=4,0x92000014=1 PPC_RET=fn_801BB95C=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000004=0,0x92000008=1,0x9200000c=1,0x92000010=4,0x92000014=1 PPC_RET=fn_801BB95C=0
// ppcdiff-plain: off the member list header is random memory; the runs set it
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_803D527C[];               // game time
void* fn_801BB95C(int);                  // new[]
void fn_801BB9E0(void*);                 // delete
}
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" {
void* memcpy(void*, const void*, ...);
void* memset(void*, int, unsigned);
void* memmove(void*, const void*, unsigned);
}
#endif
struct Actor { char p0[0x34]; Vec3f pos; char p40[0x928 - 0x40]; S32 state; char p92c[8]; S32 phase; };
struct Member {   // 0x18 bytes
    GP(Actor) who; S32 state; S32 phase; S32 slot; F32 since; F32 until;
};
template <class T> struct Array {
    GP(T) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clearOnFree;
    void Insert(int i, const T& v) {
        if (count == cap) {
            int oldSize = count * sizeof(T);
            int newSize = (count + grow) * sizeof(T);
            T* nd = (T*)fn_801BB95C(newSize);
            if (!nd) return;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data) fn_801BB9E0(data);
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        T* d = data;
        T* at = d + i;
        int tail = count - i;
        if (tail) memmove(at + 1, at, tail * sizeof(T));
        d[i] = v;
        count++;
    }
    void Add(const T& v) { Insert(count, v); }
};
struct Group { S32 f0; Array<Member> members; char p18[0x5c - 0x18]; Vec3f sum; };
static inline void Copy(Vec3f& d, const Vec3f& s) { d.x = s.x; d.y = s.y; d.z = s.z; }
static inline void Accumulate(Vec3f& d, const Vec3f& s) { d.x += s.x; d.y += s.y; d.z += s.z; }
// Adds a creature (m) to a group (g): a member record (creature, its state +0x928 and phase +0x934, slot -1, the
// current time, -1) is appended to the list at +4; the group's position sum (+0x5c) becomes the creature's position
// for the first member and accumulates it otherwise.
extern "C" void fn_800DA2C0(Group* g, Actor* m)
{
    Member e;
    e.who = m;
    e.state = m->state;
    e.phase = m->phase;
    e.slot = -1;
    e.since = lbl_803D527C[0];
    e.until = -1.0f;
    g->members.Add(e);
    if (g->members.count == 1) Copy(g->sum, m->pos);
    else Accumulate(g->sum, m->pos);
}
