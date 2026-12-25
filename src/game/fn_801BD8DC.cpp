#include "port/types.h"
struct Mtx44 {
    F32 m[16];
    void Identity() {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f;
        m[4] = 0.0f; m[5] = 1.0f; m[6] = 0.0f; m[7] = 0.0f;
        m[8] = 0.0f; m[9] = 0.0f; m[10] = 1.0f; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    }
};
struct Mgr;
struct Data { S32 f0; S32 f4[2]; S32 fc, f10, f14, f18; char pad1c[0x24]; };
struct Node {
    U8 f0, f1; U16 f2; char pad4[0xc]; Mtx44 mtx; char pad50[0x28];
    GP(Mgr) mgr; char pad7c[0x10]; F32 scale; S32 f90; GP(Data) data; char pad98[0x18];
};
struct Mgr {
    virtual void s0(); virtual void s1();
    virtual void Add(Node*);               // +0x18
    virtual void s3(); virtual void s4();
    virtual void Update(Node*);            // +0x30
};
extern "C" {
void* memset(void*, int, unsigned);
void RenderInstance__AllocInstanceData(Node*);
}
// Initialise a model node n with data block d under manager m (optionally zeroed first): flags,
// owner, scale 1, registered with m, identity transform, then m->Update.
extern "C" int fn_801BD8DC(Mgr* m, Node* n, Data* d, int clear)
{
    if (clear) {
        memset(n, 0, 0xb0);
        memset(d, 0, 0x40);
    }
    n->f2 = 0;
    n->f1 |= 0x20;
    n->data = d;
    n->mgr = m;
    n->data->f0 = 0;
    n->scale = 1.0f;
    n->f2 |= 8;
    m->Add(n);
    RenderInstance__AllocInstanceData(n);
    n->data->f14 = 0;
    n->data->f18 = 0;
    for (int i = 0; i < 2; i++) n->data->f4[i] = 0;
    n->mtx.Identity();
    m->Update(n);
    return 1;
}
