#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern char gEvents[];             // message dispatcher
extern GP(char) gActorMgr;              // object list (head at +0x2c)
extern GP(char) gWorld;              // game globals (+0x3dc/+0x3e0 players, +0x3e4 count)
extern TypeId kClass_Avatar[], kClass_Enemy[], lbl_803C5E7C[], kClass_Simple[];
extern F32 lbl_80406F68;              // pi
extern F32 lbl_80406F88;              // degrees -> radians
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
void CEventDispatcher_SendTo(void*, int, void*, void*, void*);
int fn_8002F420(void*, void*);          // object matches the find request
float atan2f(float, float);        // atan2f
int Camera__TryComputeHeadingBetweenXZPoints(void*, float, float, F32*);
}
struct FindMsg2 {
    Vec3f pos;
    F32 e, a, b2, d;
    S32 id;
    GP(char) found;
    F32 f, g;
};
struct ListNode { GP(char) obj; char pad[0x10]; GP(ListNode) next; };
static inline ListNode* Next(char* list, ListNode* n) { if (n) return n->next; return F(ListNode*, list, 0x2c); }
static inline bool IsType(char* o, TypeId* t) { return (F(unsigned, o, 0x0) & t->mask) == t->value; }
struct Game { char pad[0x3dc]; GP(char) players[2]; U32 n;
    char* Player(unsigned i) { if (i < n) return players[i]; return 0; } };
static inline char* Player(unsigned i) { return ((Game*)gWorld)->Player(i); }
static inline float Atan2(float y, float x) {
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}

// Ask an object with message 0x20134; the receiver may clear the answer. The answer lives in a
// register variable around the call: set twice, so the loop pass does not share its 1.
static inline bool Accepts(char* a, char* o) {
    int ok = 1;
    {
        S32 answer = ok;
        CEventDispatcher_SendTo(gEvents, 0x20134, &answer, a, o);
        ok = answer;
    }
    return ok == 1;
}

// Script (x, y, z, a, b, c): find request 0x200dc (range 20) sent to the players, to every
// object of type kClass_Enemy, and tested against objects of types lbl_803C5E7C / kClass_Simple
// (selected kinds, confirmed with message 0x20134). Returns (0, 0, 0, 0) if nothing was
// found, else (1, found position). A heading is computed and adjusted but not returned, as in
// the original.
extern "C" void ThwarkThrowTargetCheck(char* a, void* b) {
    FindMsg2 m;
    Vec3f* pp = &m.pos;
    pp->x = ts_PopFloat(a, b);
    pp->y = ts_PopFloat(a, b);
    pp->z = ts_PopFloat(a, b);
    m.a = ts_PopFloat(a, b);
    m.b2 = ts_PopFloat(a, b);
    m.d = ts_PopFloat(a, b);
    m.id = 0;
    m.e = 0.0f;
    m.found = 0;
    m.f = 0.0f;
    m.g = 20.0f;
    for (ListNode* n = F(ListNode*, gActorMgr, 0x2c); n; n = Next(gActorMgr, n)) {
        char* o = n->obj;
        if (IsType(o, kClass_Avatar)) {
            if (F(int, F(char*, gWorld, 0x3a0), 0x10) > 1) {
                CEventDispatcher_SendTo(gEvents, 0x200dc, &m, a, Player(0));
                CEventDispatcher_SendTo(gEvents, 0x200dc, &m, a, Player(1));
            }
        } else if (IsType(o, kClass_Enemy)) {
            CEventDispatcher_SendTo(gEvents, 0x200dc, &m, a, o);
        } else if (IsType(o, lbl_803C5E7C)) {
            if (F(int, o, 0x728) || F(int, o, 0x734)) {
                if (fn_8002F420(&m, o)) m.found = o;
            }
        } else if (IsType(o, kClass_Simple)) {
            switch (F(int, o, 0x1fc)) {
            case 0x14: case 0x15: case 0x1a: case 0x1e: case 0x1f: case 0x28: case 0x29:
            case 0x38: case 0x3a: case 0x3f: case 0x40: case 0x43: case 0x52: case 0x53:
            case 0xc7: case 0xdc:
                if (fn_8002F420(&m, o)) {
                    if (Accepts(a, o)) m.found = o;
                }
                break;
            }
        }
    }
    if (!m.found) {
        ts_PushInt(a, b, 0);
        ts_PushFloat(a, b, 0.0f);
        ts_PushFloat(a, b, 0.0f);
        ts_PushFloat(a, b, 0.0f);
    } else {
        Vec3f d;
        Vec3f* pp2 = &m.pos;
        d = F(Vec3f, m.found, 0x34) - *pp2;
        d.Normalize();
        float ang = Atan2(d.x, d.z);
        Camera__TryComputeHeadingBetweenXZPoints(&m, F(float, m.found, 0x34), F(float, m.found, 0x3c), &ang);
        ang = ang * lbl_80406F88;
        ts_PushInt(a, b, 1);
        ts_PushFloat(a, b, F(float, m.found, 0x34));
        ts_PushFloat(a, b, F(float, m.found, 0x38));
        ts_PushFloat(a, b, F(float, m.found, 0x3c));
    }
}
