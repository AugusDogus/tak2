// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_RET=fn_801BA0CC=0x92100000
#include "port/types.h"
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" void* memset(void*, int, unsigned);
#endif
#ifndef TAK2_HOST
inline void* operator new(unsigned, void* p) { return p; }
#else
#include <new>
#endif
struct Vec3f {
    F32 x, y, z;
    Vec3f() {}
    Vec3f(float a, float b, float c) { x = a; y = b; z = c; }
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
    Vec3f operator-(float s) const { return Vec3f(x - s, y - s, z - s); }
    Vec3f operator+(float s) const { return Vec3f(x + s, y + s, z + s); }
};
struct M4 {
    F32 m[16];
    void SetIdentity()
    {
        m[0] = 1.0f; m[5] = 1.0f; m[10] = 1.0f; m[15] = 1.0f;
        m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f; m[4] = 0.0f; m[6] = 0.0f; m[7] = 0.0f; m[8] = 0.0f; m[9] = 0.0f;
        m[11] = 0.0f; m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f;
    }
};
struct Box { Vec3f lo, hi; };
struct Sphere { Vec3f c; F32 r; };
struct Node { U8 b0, flags; U16 kind; char pad4[0xc]; M4 mtx; };    // 0xb0 bytes
struct SceneObj;
struct VertBuf { GP(void) d; };
struct Prims { S32 w[7]; };
extern "C" {
extern char lbl_8038B4E0[];              // vtable of the base
extern char lbl_8038B198[];              // vtable of this class
char* fn_80191044(char*, const char*, int);   // strncpy
void* fn_801BA0CC(int, int);             // aligned heap allocation
int fn_801BD8DC(SceneObj*, void*, void*, int);
int fn_8029AEA0(void*, int, int);
void* fn_802BD850(Prims*);
int fn_802BD944(Prims*, int);
void fn_802BDD68(Prims*, VertBuf*);
void* fn_802C0BCC(VertBuf*);
int fn_802C0C28(VertBuf*, int, int, void*);     // in a4=1
void fn_80307C8C(void*);
}
// Base part: a node with an identity matrix, a name and a bounding sphere with its box.
struct SceneObj {
    GP(char) vt;
    Sphere s;               // +0x04
    Box box;                // +0x14
    char name[0x14];        // +0x2c
    GP(Node) node;          // +0x40
    GP(void) data;          // +0x44
    SceneObj(const char* nm, int z = 0)
    {
        vt = lbl_8038B4E0;
        node = (Node*)fn_801BA0CC(0xb0, 8);
        data = fn_801BA0CC(0x40, 8);
        fn_80191044(name, nm, 0x13);
        name[0x13] = z;
        s.c.Set(0.0f, 0.0f, 0.0f);
        s.r = 100000.0f;
        box.lo = s.c - s.r;
        box.hi = s.c + s.r;
        fn_801BD8DC(this, node, data, 1);
        node->kind |= 0x1408;
        node->flags |= 1;
        node->mtx.SetIdentity();
        fn_80307C8C(node);
        fn_8029AEA0(node, 0, 0);
    }
};
// Vertex format element.
struct Element { S32 kind; S32 w[7]; };
struct TireTrack : SceneObj {
    VertBuf vb;             // +0x48
    Prims prims;            // +0x4c
    S32 n;                  // +0x68
    S32 handle;             // +0x6c
    U32 color;              // +0x70
    S32 id;
    U8 refs, f79;           // +0x78
    TireTrack() : SceneObj("TireTrack")
    {
        vt = lbl_8038B198;
        fn_802C0BCC(&vb);
        fn_802BD850(&prims);
        refs = 0;
        f79 = 0;
        n = 0;
        Element e;
        Element* p = &e;
        memset(p, 0, sizeof(e));
        p->kind = 2;
        fn_802C0C28(&vb, 0x20, 1, p);
        fn_802BD944(&prims, 0);
        fn_802BDD68(&prims, &vb);
        handle = -1;
    }
};
extern "C" TireTrack* fn_802F61C4(TireTrack* o)
{
    new ((void*)o) TireTrack;
    return o;
}
