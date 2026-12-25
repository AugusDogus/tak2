#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000 PPC_POKE=0x92506744=0x92600000,0x80405778=0x92300000,0x9230002c=0x92310000,0x92310000=0x92600000,0x92310004=0,0x9260008c=0,0x926001fc=0x2a,0x92600534=0,0x92600928=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000 PPC_POKE=0x92506744=0x92600000,0x80405778=0x92300000,0x9230002c=0x92310000,0x92310000=0x92600000,0x92310004=0,0x9260008c=0,0x926001fc=0x2f PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000 PPC_POKE=0x92506744=0x92600000,0x80405778=0x92300000,0x9230002c=0x92310000,0x92310000=0x92600000,0x92310004=0,0x9260008c=0,0x926001fc=0x43 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000 PPC_POKE=0x92506744=0x92600000,0x80405778=0x92300000,0x9230002c=0x92310000,0x92310000=0x92600000,0x92310004=0,0x9260008c=0,0x926001fc=0xd6
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000,fn_800B6218=0 PPC_POKE=0x92506744=0x92600000,0x80405778=0x92300000,0x9230002c=0x92310000,0x92310000=0x92600000,0x92310004=0,0x9260008c=0,0x926001fc=0x2a,0x92600534=0,0x92600928=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000 PPC_POKE=0x92506744=0x92600000,0x80405778=0x92300000,0x9230002c=0x92310000,0x92310000=0x92600000,0x92310004=0,0x9260008c=0,0x926001fc=0x2a,0x92600534=0,0x92600928=0x10
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000 PPC_POKE=0x92506744=0x92600000,0x80405778=0x92300000,0x9230002c=0x92310000,0x92310000=0x92600000,0x92310004=0,0x9260008c=0,0x926001fc=5
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000 PPC_POKE=0x92506744=0x92600000,0x80405778=0x92300000,0x9230002c=0x92310000,0x92310000=0x92600000,0x92310004=0,0x9260008c=1,0x92600090=0
// ppcdiff-run: PPC_FEWVALS=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80405778;
extern F32 lbl_80406F8C;    // 180 / pi
char* fn_801D5FBC(void*, void*, int);
void fn_80119448(char*);
int fn_800B6218(char*);
void fn_800B607C(char*);
void fn_801B74A0(Vec3f*, Vec3f*, float, float);
void fn_801E4E28(char*, Vec3f*, float);
int fn_802ABAD4(void*, int, const char*);
void fn_8010F474(char*, Vec3f*, float);
}
struct ListNode { GP(char) obj; char pad[0x10]; GP(ListNode) next; };
struct Obj {
    char p0[0x34];
    Vec3f pos;               // +0x34
    char p1[0x80 - 0x40];
    GP(void) props;          // +0x80
    char p2[0x8c - 0x84];
    S32 mortal;              // +0x8c
    S32 health;              // +0x90
    char p3[0x1fc - 0x94];
    S32 kind;                // +0x1fc
    char p4[0x27c - 0x200];
    Vec3f grapple;           // +0x27c
    Vec3f Grapple() const { return grapple; }
    int IsDead() const { int r = 0; if (mortal && health <= 0) r = 1; return r; }
};

static inline int InList(Obj* t) {
    for (ListNode* n = F(ListNode*, lbl_80405778, 0x2c); n; n = n->next)
        if ((char*)t == n->obj) return 1;
    return 0;
}
static inline float Max(float a, float b) { if (a > b) return a; return b; }
static inline float Min(float a, float b) { if (a < b) return a; return b; }

// Script (grabber): handle the grab target stored at +0x6744 (cleared here). Valid live targets
// of type 0x2a/0x2f are either released (fn_800B607C) or tossed ahead of the grabber; 0x43 (when
// grappleable) and 0xd6 pull the grabber toward the target's grapple point.
extern "C" void fn_80024518(char* a, void* b) {
    Obj* o = (Obj*)fn_801D5FBC(a, b, 0);
    fn_80119448((char*)o);
    Obj* t = F(Obj*, o, 0x6744);
    F(char*, o, 0x6744) = 0;
    if (!t) return;
    if (!InList(t)) return;
    if (t->IsDead()) return;
    Vec3f& op = o->pos;
    float dy = op.y - t->pos.y;

    int pull = 0;
    switch (t->kind) {
    case 0x2f:
    case 0x2a:
        if (t->kind == 0x2a) {
            if (F(float, t, 0x534) >= 0.0f) return;
            if (F(int, t, 0x928) == 0x10) return;
            if (F(int, t, 0x928) == 0x11) return;
        }
        if (fn_800B6218((char*)t)) {
            fn_800B607C((char*)t);
        } else {
            Vec3f p = o->pos;
            fn_801B74A0(&o->pos, &p, F(float, o, 0x36c) * lbl_80406F8C, 2.0f);
            if (dy > 0.5f) fn_801E4E28((char*)t, &p, 6.0f);
            else fn_801E4E28((char*)t, &p, 3.0f);
        }
        break;
    case 0x43:
        pull = fn_802ABAD4(t->props, 3, "bCanGrapple") != 0;
        break;
    case 0xd6:
        pull = 1;
        break;
    }
    if (pull) {
        Vec3f p = t->Grapple();
        Vec3f d = p - o->pos;
        float f = (d.Length() - 10.0f) * 0.1375f + 0.25f;
        f = Max(f, 0.25f);
        f = Min(f, 3.0f);
        fn_8010F474((char*)o, &p, f);
        F(Obj*, F(char*, o, 0x438), 0x1378) = t;
    }
}
