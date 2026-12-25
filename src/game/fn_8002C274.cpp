#include "port/types.h"
#include "math/vec.h"
#include "game/alloc.h"
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" {
void* memset(void*, int, unsigned);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned);
}
#endif
extern "C" {
extern Mtx33 lbl_803D6148;           // default orientation (first row used)
char* ts_PopActor(void*, void*, int);   // script object argument
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, void*);
int strcmp(const char*, const char*);   // case-insensitive compare
void Bone__SetHidden(void*, int);
}

template <class T> struct Array {
    GP(T) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clearOnFree;
    S32 f14;
    Array<T>* Init(int n, int clear = 0)
    {
        data = n ? PORT_NEW_ARR(T, n) : 0;
        grow = 8;
        count = 0;
        f14 = 0;
        cap = n;
        clearOnFree = clear;
        if (clearOnFree && data) memset(data, 0, n * sizeof(T));
        return this;
    }
    T& operator[](int i) { return data[i]; }
    int Insert(int i, const T& v)
    {
        if (count == cap) {
            int oldSize = count * sizeof(T);
            int newSize = (count + grow) * sizeof(T);
            T* nd = (T*)PORT_NEW_ARR(char, newSize);
            if (!nd) return 0;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data) PORT_DELETE(data);
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        T* d = data;
        T* at = d + i;
        int tail = count - i;
        if (tail) memmove(at + 1, at, tail * sizeof(T));
        d[i] = v;
        count++;
        return 1;
    }
    int Add(const T& v) { return Insert(count, v); }
};

struct Mtx44 { F32 m[16]; };
struct NodeDef { char p0[0xb0]; char name[1]; };
struct Node { Mtx44 mtx; char p40[0x98]; GP(NodeDef) def; char pdc[4]; };
struct Skel { U16 count; char p2[0xe]; GP(Node) nodes; Node* At(int i) { return &nodes[i]; } };
struct Rot : Mtx33 {
    Vec3f Row1() const { return Vec3f(m[3], m[4], m[5]); }
    Vec3f Row2() const { return Vec3f(m[6], m[7], m[8]); }
    void SetRows(const Vec3f& a, const Vec3f& b, const Vec3f& c)
    {
        m[0] = a.x; m[1] = a.y; m[2] = a.z;
        m[3] = b.x; m[4] = b.y; m[5] = b.z;
        m[6] = c.x; m[7] = c.y; m[8] = c.z;
    }
};
struct Mtx4 {
    F32 m[16];
    Vec3f Row1() const { return Vec3f(m[4], m[5], m[6]); }
    Vec3f Row2() const { return Vec3f(m[8], m[9], m[10]); }
};
struct Model { char p0[0xc]; GP(Skel) skel; Mtx4 mtx; };
struct Obj { char p0[0x34]; Vec3f pos; Rot rot; char p64[0x1c]; GP(Model) model; };
struct Thread { char p0[0xc8]; GP(Obj) self; };

static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }

// Script: mirror object `src` across the plane of `plane` (position, and the first two basis
// rows) onto this entity, then remap its skeleton entries by name from src's skeleton.
// Third argument: an existing index remap array to reuse (0: build one; entries with no match
// get -1 and are hidden). Returns the remap array.
extern "C" void MirrorImage__Update(char* a, void* b) {
    Obj* src = (Obj*)ts_PopActor(a, b, 0);
    Obj* plane = (Obj*)ts_PopActor(a, b, 0);
    Array<S32>* remap = (Array<S32>*)ts_PopInt(a, b);
    Obj* dst = ((Thread*)a)->self;
    Vec3f P = plane->pos;
    Vec3f N = plane->rot.Row2();
    Vec3f d = src->pos - P;
    Vec3f in = d - N * Dot(d, N);
    dst->pos = src->pos - (d - in) * 2.0f;

    Vec3f v = src->model->mtx.Row2();
    v.Normalize();
    in = v - N * Dot(v, N);
    Vec3f A = in * 2.0f - v;
    Vec3f B = *(Vec3f*)&lbl_803D6148;
    if (!(__builtin_fabsf(N.y) < 1e-7f)) {
        Vec3f u = src->model->mtx.Row1();
        u.Normalize();
        in = u - N * Dot(u, N);
        B = in * 2.0f - u;
    }
    Vec3f C = Cross(B, A);
    dst->rot.SetRows(C, B, A);

    if (src->model->skel && dst->model->skel) {
        if (!remap) {
            remap = PORT_NEW(Array<S32>)->Init(src->model->skel->count);
            Node* e = dst->model->skel->nodes;
            for (int j = 0; j < dst->model->skel->count; j++, e++) {
                Node* s = src->model->skel->nodes;
                S32 k = 0;
                while (k < src->model->skel->count && strcmp(s->def->name, e->def->name)) {
                    k++;
                    s++;
                }
                if (k == src->model->skel->count) k = -1;
                if (j == 0) k = j;
                remap->Add(k);
                if (k == -1) Bone__SetHidden(e, 0);
            }
        }
        Node* e = dst->model->skel->nodes;
        for (int j = 0; j < dst->model->skel->count; j++, e++) {
            int k = (*remap)[j];
            if (k != -1) e->mtx = src->model->skel->At(k)->mtx;
        }
    }
    ts_PushInt(a, b, remap);
}
