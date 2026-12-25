#include "port/types.h"
extern "C" char lbl_8036B4A0[];
extern "C" char lbl_8036D610[];
extern "C" char lbl_8036B540[];
extern "C" char lbl_8036B520[];
struct Actor { S32 x; };
typedef void (Actor::*Handler)();
struct Hook {
    GP(void) owner;
    GP(char) vt;
    Hook() { vt = lbl_8036D610; owner = 0; }
};
struct HookA : Hook {
    S32 m8;
    Handler fn;
    S32 m14;
    HookA() { vt = lbl_8036B540; m8 = 0; fn = 0; }
};
struct HookB : Hook {
    S32 m8;
    Handler fn;
    S32 m14;
    HookB() { vt = lbl_8036B520; m8 = 0; fn = 0; }
};
struct O;
extern "C" int fn_8011F294(char*, int, O*);
extern "C" int fn_80128FB0(char*, int, O*);
extern "C" int fn_80155534(char*, int, O*);
extern "C" int fn_8017A808(char*, int, O*);
struct O {
    S32 id;
    GP(char) vt;
    char m8[8];
    char m10[0x1a4];
    char m1b4[0x104];
    char m2b8[0x128];
    char m3e0[0x128];
    HookA a;
    HookB b;
    S32 m538, m53c, m540;
};
inline void* operator new(unsigned, void* p) { return p; }
extern "C" O* fn_80129B68(O* p, int a)
{
    p->id = a;
    p->vt = lbl_8036B4A0;
    fn_8011F294(p->m10, a, p);
    fn_80128FB0(p->m1b4, a, p);
    fn_80155534(p->m2b8, a, p);
    fn_8017A808(p->m3e0, a, p);
    new (&p->a) HookA;
    new (&p->b) HookB;
    p->m538 = 0;
    p->m540 = 0;
    p->m53c = 0;
    return p;
}
