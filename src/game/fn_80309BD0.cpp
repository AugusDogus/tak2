#include "port/types.h"
struct X { char d[0x18]; virtual ~X(); };
extern "C" char WorldSpaceDistortion__vtable[]; extern "C" char lbl_8038B4E0[]; extern "C" char lbl_80384500[];
extern "C" void fn_802EA61C(char*, int); extern "C" void SwooshStreak__DestroyResource(char*, int); extern "C" void SceneMgr__DetachInstance(char*, int); extern "C" int MemFree(char*);
struct Distortion {
    GP(char) vt; char pad4[0x3c]; GP(char) m40; GP(char) m44; char pad48[0x4c]; GP(char) m94; char pad98[0xc];
    GP(char) angles; GP(X) ma8; GP(char) mac;
};
// WorldSpaceDistortion destructor: free the owned objects, then the inlined RenderEffectNamed and RenderEffect destructors.
extern "C" void WorldSpaceDistortion__dtor(Distortion* p, int f)
{
    p->vt = WorldSpaceDistortion__vtable;
    char* o = p->m94;
    if (o) { fn_802EA61C(o + 0xc, 2); operator delete(o); }
    if (p->ma8) { X* q = p->ma8; delete q; }
    p->ma8 = 0;
    if (p->mac) { char* q = p->mac; if (q) SwooshStreak__DestroyResource(q, 3); }
    p->mac = 0;
    if (p->angles) delete[] (char*)p->angles;
    p->angles = 0;
    p->vt = lbl_8038B4E0;
    SceneMgr__DetachInstance(p->m40, 0);
    MemFree(p->m40);
    MemFree(p->m44);
    p->vt = lbl_80384500;
    if (f & 1) operator delete(p);
}
