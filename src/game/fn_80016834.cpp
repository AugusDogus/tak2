#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) lbl_80405778;              // object list (head at +0x2c)
extern TypeId lbl_803C5E3C[], lbl_803C5E8C[], lbl_803C5E7C[];
extern F32 lbl_80406F8C;              // radians -> degrees
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
int fn_8002F420(void*, void*);          // object matches the find request
int fn_800862D4(void*, int);
S32* fn_80086358(void*, int);
char* fn_80080810(int, Mtx33*, Vec3f* pos, Vec3f* up, Vec3f* vel, char* owner, S32* slot, int, char* target);  // fire projectile
void fn_801B74A0(Vec3f* from, Vec3f* to, float yawDeg, float dist);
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
extern "C" void fn_80016834(char* a, void* b) {
    char* shooter = PORT_PTR(char, fn_802AB650(a, b));
    int count = fn_802AB650(a, b);
    FindMsg2 m;
    Vec3f* pp = &m.pos;
    m.pos.x = fn_802AB6B8(a, b);
    pp->y = fn_802AB6B8(a, b);
    pp->z = fn_802AB6B8(a, b);
    m.a = fn_802AB6B8(a, b);
    m.b2 = fn_802AB6B8(a, b);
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
    for (ListNode* n = F(ListNode*, lbl_80405778, 0x2c); n; n = Next(lbl_80405778, n)) {
        char* o = n->obj;
        if (F(unsigned short, F(char*, o, 0x80), 0x2) & 1) continue;
        int ok = 0;
        if (IsType(o, lbl_803C5E3C)) {
            if (fn_8002F420(&m, o)) ok = 1;
        } else if (IsType(o, lbl_803C5E8C)) {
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
        fn_801B74A0(sp, &pos, (F(float, shooter, 0x36c) + 1.57f) * lbl_80406F8C, 1.5f);
        char* p = fn_80080810(kind, &rot, &pos, &up, &vel, shooter, slot, 0, (char*)found);
        if (p) F(int, p, 0x3dc) = found;
        fn_800862D4(eq, 0x62);
        slot = fn_80086358(eq, 0x62);
        kind = *slot;
        pos = *sp;
        pos.y += 5.0f;
        fn_801B74A0(sp, &pos, (F(float, shooter, 0x36c) - 1.57f) * lbl_80406F8C, 1.5f);
        p = fn_80080810(kind, &rot, &pos, &up, &vel, shooter, slot, 0, (char*)found);
        if (p) F(int, p, 0x3dc) = found;
    }
}
// ppcdiff-run: PPC_POKE=0x80405778=0x92800000,0x9280002c=0x92810000,0x92810000=0x92820000,0x92810014=0x92811000,0x92811000=0x92821000,0x92811014=0x92812000,0x92812000=0x92822000,0x92812014=0x92813000,0x92813000=0x92823000,0x92813014=0,0x803C5E3C=0x1000,0x803C5E40=0xff00,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5E7C=0x3000,0x803C5E80=0xff00,0x92820000=0x1055,0x92821000=0x2055,0x92822000=0x3055,0x92823000=0x4055,0x92820080=0x92830000,0x92821080=0x92831000,0x92822080=0x92832000,0x92823080=0x92833000,0x92830000=0,0x92831000=0,0x92832000=0,0x92833000=0,0x92820034=0x41200000,0x92820038=0,0x9282003c=0,0x92821034=0x40000000,0x92821038=0,0x9282103c=0,0x92822034=0x40a00000,0x92822038=0,0x9282203c=0,0x9250036c=0,0x92500034=0,0x92500038=0,0x9250003c=0 PPC_RETSEQ=fn_802AB650=0x92500000/2 PPC_RET=fn_8002F420=1,fn_80086358=0x92900000,fn_80080810=0x92a00000 PPC_RETFSEQ=fn_802AB6B8=1.0/0.0/0.0/3.0/4.0
// ppcdiff-run: PPC_POKE=0x80405778=0x92800000,0x9280002c=0x92810000,0x92810000=0x92820000,0x92810014=0x92811000,0x92811000=0x92821000,0x92811014=0x92812000,0x92812000=0x92822000,0x92812014=0x92813000,0x92813000=0x92823000,0x92813014=0,0x803C5E3C=0x1000,0x803C5E40=0xff00,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5E7C=0x3000,0x803C5E80=0xff00,0x92820000=0x1055,0x92821000=0x2055,0x92822000=0x3055,0x92823000=0x4055,0x92820080=0x92830000,0x92821080=0x92831000,0x92822080=0x92832000,0x92823080=0x92833000,0x92830000=0,0x92831000=0,0x92832000=0,0x92833000=0,0x92820034=0x41200000,0x92820038=0,0x9282003c=0,0x92821034=0x40000000,0x92821038=0,0x9282103c=0,0x92822034=0x40a00000,0x92822038=0,0x9282203c=0,0x9250036c=0,0x92500034=0,0x92500038=0,0x9250003c=0 PPC_RETSEQ=fn_802AB650=0x92500000/5 PPC_RET=fn_8002F420=1,fn_80086358=0x92900000,fn_80080810=0 PPC_RETFSEQ=fn_802AB6B8=1.0/0.0/0.0/3.0/4.0
// ppcdiff-run: PPC_POKE=0x80405778=0x92800000,0x9280002c=0x92810000,0x92810000=0x92820000,0x92810014=0x92811000,0x92811000=0x92821000,0x92811014=0x92812000,0x92812000=0x92822000,0x92812014=0x92813000,0x92813000=0x92823000,0x92813014=0,0x803C5E3C=0x1000,0x803C5E40=0xff00,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5E7C=0x3000,0x803C5E80=0xff00,0x92820000=0x1055,0x92821000=0x2055,0x92822000=0x3055,0x92823000=0x4055,0x92820080=0x92830000,0x92821080=0x92831000,0x92822080=0x92832000,0x92823080=0x92833000,0x92830000=0,0x92831000=0,0x92832000=0,0x92833000=0,0x92820034=0x41200000,0x92820038=0,0x9282003c=0,0x92821034=0x40000000,0x92821038=0,0x9282103c=0,0x92822034=0x40a00000,0x92822038=0,0x9282203c=0,0x9250036c=0,0x92500034=0,0x92500038=0,0x9250003c=0,0x92831000=0x00010000 PPC_RETSEQ=fn_802AB650=0x92500000/3 PPC_RET=fn_8002F420=1,fn_80086358=0x92900000,fn_80080810=0x92a00000 PPC_RETFSEQ=fn_802AB6B8=1.0/0.0/0.0/3.0/4.0
// ppcdiff-run: PPC_POKE=0x80405778=0x92800000,0x9280002c=0x92810000,0x92810000=0x92820000,0x92810014=0x92811000,0x92811000=0x92821000,0x92811014=0x92812000,0x92812000=0x92822000,0x92812014=0x92813000,0x92813000=0x92823000,0x92813014=0,0x803C5E3C=0x1000,0x803C5E40=0xff00,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5E7C=0x3000,0x803C5E80=0xff00,0x92820000=0x1055,0x92821000=0x2055,0x92822000=0x3055,0x92823000=0x4055,0x92820080=0x92830000,0x92821080=0x92831000,0x92822080=0x92832000,0x92823080=0x92833000,0x92830000=0,0x92831000=0,0x92832000=0,0x92833000=0,0x92820034=0x41200000,0x92820038=0,0x9282003c=0,0x92821034=0x40000000,0x92821038=0,0x9282103c=0,0x92822034=0x40a00000,0x92822038=0,0x9282203c=0,0x9250036c=0,0x92500034=0,0x92500038=0,0x9250003c=0 PPC_RETSEQ=fn_802AB650=0x92500000/2 PPC_RET=fn_8002F420=0,fn_80086358=0x92900000,fn_80080810=0x92a00000 PPC_RETFSEQ=fn_802AB6B8=1.0/0.0/0.0/3.0/4.0
// ppcdiff-run: PPC_POKE=0x80405778=0x92800000,0x9280002c=0x92810000,0x92810000=0x92820000,0x92810014=0x92811000,0x92811000=0x92821000,0x92811014=0x92812000,0x92812000=0x92822000,0x92812014=0x92813000,0x92813000=0x92823000,0x92813014=0,0x803C5E3C=0x1000,0x803C5E40=0xff00,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5E7C=0x3000,0x803C5E80=0xff00,0x92820000=0x1055,0x92821000=0x2055,0x92822000=0x3055,0x92823000=0x4055,0x92820080=0x92830000,0x92821080=0x92831000,0x92822080=0x92832000,0x92823080=0x92833000,0x92830000=0,0x92831000=0,0x92832000=0,0x92833000=0,0x92820034=0x41200000,0x92820038=0,0x9282003c=0,0x92821034=0x40000000,0x92821038=0,0x9282103c=0,0x92822034=0x40a00000,0x92822038=0,0x9282203c=0,0x9250036c=0,0x92500034=0,0x92500038=0,0x9250003c=0 PPC_RETSEQ=fn_802AB650=0x92500000/2 PPC_RET=fn_8002F420=0,fn_80086358=0x92900000,fn_80080810=0 PPC_RETFSEQ=fn_802AB6B8=1.0/0.0/0.0/3.0/4.0
