#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) gActorMgr;              // object list (head at +0x2c)
extern TypeId kClass_Fighter[], kClass_Enemy[], lbl_803C5E7C[];
extern F32 lbl_80406F8C;              // radians -> degrees
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
int fn_8002F420(void*, void*);          // object matches the find request
int fn_800862D4(void*, int);
S32* fn_80086358(void*, int);
char* fn_80080810(int, Mtx33*, Vec3f* pos, Vec3f* up, Vec3f* vel, char* owner, S32* slot, int, char* target);  // fire projectile
void MathUtil__OffsetPointXZByAngle(float yawDeg, float dist, Vec3f* from, Vec3f* to);
}
struct FindMsg2 {
    Vec3f pos;
    F32 e, a, b2, d;
    S32 id;
    GP(char) found;
    F32 f, g;
};
struct Hit { GP(char) obj; F32 dist; };
struct ListNode { GP(char) obj; char pad[0x10]; GP(ListNode) next; };
static inline ListNode* Next(char* list, ListNode* n) { if (n) return n->next; return F(ListNode*, list, 0x2c); }
static inline bool IsType(char* o, TypeId* t) { return (F(unsigned, o, 0x0) & t->mask) == t->value; }
static inline void SetIdentity(Mtx33& r) {
    r.m[0] = 1.0f; r.m[1] = 0.0f; r.m[2] = 0.0f;
    r.m[3] = 0.0f; r.m[4] = 1.0f; r.m[5] = 0.0f;
    r.m[6] = 0.0f; r.m[7] = 0.0f; r.m[8] = 1.0f;
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }

// Script (shooter, count, x, y, z, a, b): collect the 10 nearest matching targets around
// (x, y, z) and fire one of the shooter's 0x62 projectiles at each of the first count of them;
// with no target at all, fire two projectiles to either side of the shooter's heading.
extern "C" void LightningStrike(char* a, void* b) {
    char* shooter = PORT_PTR(char, ts_PopInt(a, b));
    int count = ts_PopInt(a, b);
    FindMsg2 m;
    Vec3f* pp = &m.pos;
    m.pos.x = ts_PopFloat(a, b);
    pp->y = ts_PopFloat(a, b);
    pp->z = ts_PopFloat(a, b);
    m.a = ts_PopFloat(a, b);
    m.b2 = ts_PopFloat(a, b);
    m.d = 0.0f;
    m.id = 0;
    m.e = 0.0f;
    m.found = 0;
    m.f = 0.0f;
    m.g = 0.0f;
    Mtx33 rot;
    SetIdentity(rot);
    Vec3f up, vel;
    vel.x = 0.0f; vel.y = 0.0f; vel.z = 0.0f;
    up.Set(0.0f, -13.0f, 0.0f);
    Vec3f pos;
    Hit hits[10];
    int found = 0;
    int i;
    for (i = 0; i < 10; i++) {
        hits[i].obj = 0;
        hits[i].dist = 10000.0f;
    }
    for (ListNode* n = F(ListNode*, gActorMgr, 0x2c); n; n = Next(gActorMgr, n)) {
        char* o = n->obj;
        if (F(unsigned short, F(char*, o, 0x80), 0x2) & 1) continue;
        int ok = 0;
        if (IsType(o, kClass_Fighter)) {
            if (fn_8002F420(&m, o)) ok = 1;
        } else if (IsType(o, kClass_Enemy)) {
            if (fn_8002F420(&m, o)) ok = 1;
        } else if (IsType(o, lbl_803C5E7C)) {
            if (fn_8002F420(&m, o)) ok = 1;
        }
        m.found = 0;
        if (ok) {
            Vec3f d;
            d = F(Vec3f, o, 0x34) - m.pos;
            float d2 = LenSq(d);
            int seen = found + 1;
            for (i = 0; i < 10; i++) {
                if (d2 < hits[i].dist) {
                    for (int j = 8; j >= i; j--) {
                        hits[j + 1].obj = hits[j].obj;
                        hits[j + 1].dist = hits[j].dist;
                    }
                    hits[i].obj = o;
                    hits[i].dist = d2;
                    break;
                }
            }
            found = seen;
        }
    }
    S32* slot;
    int kind;
    if (found) {
        for (i = 0; i < count; i++) {
            if (!hits[i].obj) continue;
            fn_800862D4(shooter + 0x5c4c, 0x62);
            slot = fn_80086358(shooter + 0x5c4c, 0x62);
            kind = *slot;
            pos = F(Vec3f, hits[i].obj, 0x34);
            pos.y += 5.0f;
            char* p = fn_80080810(kind, &rot, &pos, &up, &vel, shooter, slot, 0, 0);
            if (p) {
                F(float, p, 0x19c) = 0.1f;
                F(float, p, 0x1a0) = 10.0f;
                F(char*, p, 0x3dc) = hits[i].obj;
            }
        }
    } else {
        char* eq = shooter + 0x5c4c;
        Vec3f* sp = &F(Vec3f, shooter, 0x34);
        fn_800862D4(eq, 0x62);
        slot = fn_80086358(eq, 0x62);
        kind = *slot;
        pos = *sp;
        pos.y += 5.0f;
        MathUtil__OffsetPointXZByAngle((F(float, shooter, 0x36c) + 1.57f) * lbl_80406F8C, 1.5f, sp, &pos);
        char* p = fn_80080810(kind, &rot, &pos, &up, &vel, shooter, slot, 0, (char*)found);
        if (p) F(int, p, 0x3dc) = found;
        fn_800862D4(eq, 0x62);
        slot = fn_80086358(eq, 0x62);
        kind = *slot;
        pos = *sp;
        pos.y += 5.0f;
        MathUtil__OffsetPointXZByAngle((F(float, shooter, 0x36c) - 1.57f) * lbl_80406F8C, 1.5f, sp, &pos);
        p = fn_80080810(kind, &rot, &pos, &up, &vel, shooter, slot, 0, (char*)found);
        if (p) F(int, p, 0x3dc) = found;
    }
}
