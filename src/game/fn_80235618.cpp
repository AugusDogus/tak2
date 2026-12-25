// ppcdiff-run: PPC_POKE=a3+0x2c=0x02000000,a3+0x38=0x01000000,a3+0x30=0x03000000
// ppcdiff-run: PPC_POKE=a3+0x2c=0x02000000,a3+0x38=0x01000000,a3+0x30=0x03000000 PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a3+0x2c=0,a3+0x38=0,a3+0x30=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a3+0x2c=0x01000000,a3+0x38=0x02000000,a3+0x30=0x01000000 PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff-plain: off random counts in the blob header make every loop run to the step limit; only runs with small swapped counts are meaningful
#include "port/types.h"
#include "math/vec.h"
// Byte swap of F32/S32/U32/U16 values by overloads: x = Swap(x);  SwapAt(&a[i]) in loops. Proved by fn_80230E14 and fn_80231084 (retail bytes); needs port/types.h.
static inline F32 Swap(F32 in)
{
    F32 out;
    char* i = (char*)&in;
    char* o = (char*)&out;
    o[0] = i[3];
    o[1] = i[2];
    o[2] = i[1];
    o[3] = i[0];
    return out;
}
static inline S32 Swap(S32 in)
{
    S32 out;
    char* i = (char*)&in;
    char* o = (char*)&out;
    o[0] = i[3];
    o[1] = i[2];
    o[2] = i[1];
    o[3] = i[0];
    return out;
}
static inline U32 Swap(U32 in)
{
    U32 out;
    char* i = (char*)&in;
    char* o = (char*)&out;
    o[0] = i[3];
    o[1] = i[2];
    o[2] = i[1];
    o[3] = i[0];
    return out;
}
static inline char* Bytes(U16& v) { return (char*)&v; }
static inline U16 Swap(U16 in)
{
    U16 out;
    char* i = (char*)&in + 1;
    char* o = Bytes(out);
    o[0] = *i;
    o[1] = *(char*)&in;
    return out;
}
struct Face;
extern "C" void fn_80237AF0(Face*, unsigned char);
static inline void SwapVec(Vec3f& v) { v.x = Swap(v.x); v.y = Swap(v.y); v.z = Swap(v.z); }
struct Face {
    S32 pad0;
    U16 h4, h6;
    Vec3f normal;
    S32 a, b;
    unsigned char c[3], set;
    S32 pad20;
    // Converts the record from file order and sets its vertex set.
    void Load(unsigned char s)
    {
        a = Swap(a);
        b = Swap(b);
        SwapVec(normal);
        h4 = Swap(h4);
        fn_80237AF0(this, s);
    }
};
struct Header {
    S32 version;
    Vec3f lo, hi, centre;
    F32 radius;
    U32 vertCount;
    S32 faceCount;
    S32 n34;
    U32 count2;
    S32 pad;
    Vec3f* Verts() { return (Vec3f*)(this + 1); }
};
struct FaceList { S32 first; GP(Face) faces; S32 count; void Set(Face* f, int n) { first = 0; faces = f; count = n; } };
struct FaceRef { GP(Face) faces; S32 count; };
struct Mesh {
    S32 id;
    GP(Header) hdr;
    GP(Vec3f) verts;
    GP(Vec3f) verts2;
    unsigned char set;
    GP(Face) faces;
    GP(char) tree;
    FaceList list;
    FaceRef ref;
};
extern "C" {
unsigned char fn_80236D28(Vec3f*, Vec3f*);
void fn_80237AF0(Face*, unsigned char);
void fn_80232BF4(char*, Header*);
void fn_802378D4(FaceRef*, Face*, int);
}
// Loader of a mesh blob written by the PC tools (little-endian): swaps the header, the two vertex arrays and the face
// records in place and points the mesh at them.
extern "C" void fn_80235618(Mesh* m, int id, Header* h)
{
    m->id = id;
    m->hdr = h;
    h->version = Swap(h->version);
    SwapVec(h->lo);
    SwapVec(h->hi);
    SwapVec(h->centre);
    h->radius = Swap(h->radius);
    h->faceCount = Swap(h->faceCount);
    h->n34 = Swap(h->n34);
    h->vertCount = Swap(h->vertCount);
    h->count2 = Swap(h->count2);
    m->verts = m->hdr->Verts();
    m->verts2 = m->verts + m->hdr->vertCount;
    m->faces = (Face*)(m->verts2 + m->hdr->count2);
    for (unsigned i = 0; i < m->hdr->vertCount; i++) SwapVec(m->verts[i]);
    for (unsigned i = 0; i < m->hdr->count2; i++) SwapVec(m->verts2[i]);
    m->set = fn_80236D28(m->verts, m->verts2);
    for (int i = 0; i < m->hdr->faceCount; i++) {
        m->faces[i].Load(m->set);
    }
    m->tree = (char*)(m->faces + m->hdr->faceCount);
    fn_80232BF4(m->tree, h);
    m->list.Set(m->faces, m->hdr->faceCount);
    fn_802378D4(&m->ref, m->faces, m->hdr->faceCount);
}
