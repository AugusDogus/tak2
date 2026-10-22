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
extern F32 lbl_8034716C[], lbl_80347170[], lbl_80347174[], lbl_80347178[], lbl_8034717C[];
extern F32 lbl_80347180[], lbl_80347184[], lbl_80347188[];
extern F32 lbl_80406F8C;    // 180 / pi
extern char lbl_80347160[];   // "bCanGrapple"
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

static inline int InList(char* t) {
    for (ListNode* n = F(ListNode*, lbl_80405778, 0x2c); n; n = n->next)
        if (t == n->obj) return 1;
    return 0;
}

// Script (grabber): handle the grab target stored at +0x6744 (cleared here). Valid live targets
// of type 0x2a/0x2f are either released (fn_800B607C) or tossed ahead of the grabber; 0x43 (when
// grappleable) and 0xd6 pull the grabber toward the target's grapple point.
extern "C" void fn_80024518(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    fn_80119448(o);
    char* t = F(char*, o, 0x6744);
    F(char*, o, 0x6744) = 0;
    if (!t) return;
    if (!InList(t)) return;
    int dead = 0;
    if (F(int, t, 0x8c) && F(int, t, 0x90) <= 0) dead = 1;
    if (dead) return;
    Vec3f p;
    Vec3f* pp = &p;
    Vec3f* op = &F(Vec3f, o, 0x34);
    float dy = op->y - F(float, t, 0x38);
    int pull = 0;
    switch (F(int, t, 0x1fc)) {
    case 0x2f:
    case 0x2a:
        if (F(int, t, 0x1fc) == 0x2a) {
            if (F(float, t, 0x534) >= lbl_8034716C[0]) return;
            if (F(int, t, 0x928) == 0x10) return;
            if (F(int, t, 0x928) == 0x11) return;
        }
        if (fn_800B6218(t)) {
            fn_800B607C(t);
        } else {
            p = *op;
            fn_801B74A0(op, pp, F(float, o, 0x36c) * lbl_80406F8C, lbl_80347170[0]);
            fn_801E4E28(t, pp, dy > lbl_80347174[0] ? lbl_80347178[0] : lbl_8034717C[0]);
        }
        break;
    case 0x43:
        pull = fn_802ABAD4(F(void*, t, 0x80), 3, lbl_80347160) != 0;
        break;
    case 0xd6:
        pull = 1;
        break;
    }
    if (pull) {
        p = F(Vec3f, t, 0x27c);
        Vec3f d = *pp - *op;
        float f = (d.Length() - lbl_80347180[0]) * lbl_80347184[0] + lbl_80347188[0];
        float r = lbl_80347188[0];
        if (f > r) r = f;
        f = r;
        r = lbl_8034717C[0];
        if (f < r) r = f;
        fn_8010F474(o, pp, r);
        F(char*, F(char*, o, 0x438), 0x1378) = t;
    }
}
