// ppcdiff-plain: off the entry count is random; the runs set it
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=3,0x92000004=0x92100000,0x92100000=0x92200000,0x92100018=0x92210000,0x92100030=0x92220000 PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=3,0x92000004=0x92100000,0x92100000=0x92200000,0x92100018=0x92210000,0x92100030=0x92220000 PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=3,0x92000004=0x92100000,0x92100000=0x92200000,0x92100018=0x92210000,0x92100030=0x92220000,0x92200928=1,0x92100004=1,0x92200934=2,0x92100008=2,0x9210000c=4,0x92100014=0xc61c4000,0x92210928=1,0x9210001c=1,0x92210934=2,0x92100020=2,0x92100024=1,0x9210002c=0xc61c4000,0x92220928=1,0x92100034=1,0x92220934=2,0x92100038=2,0x9210003c=0xffffffff
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=2,0x92000004=0x92100000,0x92100000=0x92200000,0x92100018=0x92210000,0x92200928=1,0x92100004=1,0x92200934=2,0x92100008=2,0x9210000c=4,0x92100014=0x461c4000,0x92210928=1,0x9210001c=1,0x92210934=3,0x92100020=2
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=0
#include "port/types.h"
#include "math/vec.h"
struct Clock { char p0[0x20]; F32 now; };
struct Actor { char p0[0x34]; Vec3f pos; char p40[0x928 - 0x40]; S32 state; char p92c[8]; S32 phase; };
struct Member {   // 0x18 bytes
    GP(Actor) who; S32 state; S32 phase; S32 next; F32 since; F32 until;
};
template <class T> struct Array {
    GP(T) data;
    S32 count, cap, grow, clearOnFree, f14;
    int Count() const { return count; }
    T& operator[](int i) { return data[i]; }
};
struct Group {
    S32 id;                 // +0
    Array<Member> members;  // +4
    Vec3f points[4];        // +0x1c
    S32 used[4];            // +0x4c
    Vec3f sum;              // +0x5c
    S32 on;                 // +0x68
    F32 time;               // +0x6c
};
extern "C" {
extern Clock lbl_803D525C;
void fn_800B65C8(Actor*, int);            // set state
void fn_800D8298(Group*, int);            // entry changed (empty in this build)
Actor* fn_80118788(Vec3f*);   // in a1=3               // nearest player
}
static inline void SubZ(Vec3f& v, float d) { v.z -= d; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void AddZ(Vec3f& v, float d) { v.z += d; }
// Once per frame, the creature group manager (g) refreshes four attack points around the player nearest the
// origin (2 units before/behind in z, +0x1c/+0x28, and left/right in x, +0x34/+0x40) and tracks its members
// (0x18-byte entries at +4, count +8: creature, last state, last phase, queued state, since, due): a state or
// phase change is recorded, and a queued state whose time has come is applied.
extern "C" void fn_800D804C(Group* g)
{
    if (lbl_803D525C.now == g->time) return;
    g->time = lbl_803D525C.now;
    Vec3f org;
    Zero(org);
    PORT_TEMP(Vec3f, at)(org);
    Actor* t = fn_80118788(&at);
    g->points[0] = t->pos;
    g->points[1] = t->pos;
    g->points[2] = t->pos;
    g->points[3] = t->pos;
    SubZ(g->points[0], 2.0f);
    AddZ(g->points[1], 2.0f);
    g->points[2].x -= 2.0f;
    g->points[3].x += 2.0f;
    for (int i = 0; i < g->members.Count(); i++) {
        Member& m = g->members[i];
        if (m.who->state != m.state) {
            m.state = m.who->state;
            m.since = lbl_803D525C.now;
            m.phase = m.who->phase;
            fn_800D8298(g, i);
        } else if (m.who->phase != m.phase) {
            m.phase = m.who->phase;
            fn_800D8298(g, i);
        } else if (m.next != -1 && m.until <= lbl_803D525C.now) {
            if (m.who->state != m.next) {
                fn_800B65C8(m.who, m.next);
                m.state = m.next;
                m.since = lbl_803D525C.now;
                m.phase = m.who->phase;
                fn_800D8298(g, i);
            } else {
                fn_800D8298(g, i);
            }
            m.until = -1.0f;
            m.next = -1;
        }
    }
}
