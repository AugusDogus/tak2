#include "port/types.h"
#include "game/alloc.h"
struct TexCoord {
    S32 u, v;
};
struct Layer {
    S16 texture;
    U8 b2, b3, b4, b5, b6;
    char pad7[0x21];
};
struct Shape {
    char pad0[4];
    U8 layerCount;
    char pad5;
    Layer layers[1];
};
struct Mesh {
    GP(Shape) shape;
    GP(U16) verts;
    GP(TexCoord) coords;
    GP(U16) stripEnds;
    GP(U16) indices;
    U16 vertCount;
    U16 stripCount;
};
struct Vertex {
    F32 pos[3];
    U16 countA;
    U16 countB;
    char pad10[8];
    U8 bone;
    U8 flags;
};
struct Model {
    char pad0[4];
    GP(Vertex) verts;
    char pad8[0x10];
    GP(Mesh) meshes;
    char pad1c[4];
    S32 f20;
    S32 f24;
    U16 vertCount;
    U16 count2a;
    U16 count2c;
    U16 count2e;
    char pad30[2];
    U16 meshCount;
    char pad34[4];
    char name[1];
};
struct Buffer {
    char pad0[0x24];
    S32 stride;
    char pad28[4];
    GP(char) data;
    S32 size;
    char pad34[4];
    S32 colorOffset;
    char pad3c[8];
    S32 coordOffset[8];
};
struct VertexBuffer {
    GP(Buffer) buf;
};
struct Strip {
    S32 f0, f4, f8, fc, f10, f14;
    GP(void) vt;
    void Set(int a, int b)
    {
        f4 = a;
        f8 = b;
    }
};
struct Ref {
    GP(VertexBuffer) vb;
    S32 vertex;
};
struct Entry {
    GP(Ref) refs;
    char pad4[0x1c];
    S32 bone;
#ifdef TAK2_HOST
    void* operator new[](size_t n) { return port_alloc(n, 1); }
#endif
    Entry() {}
};
struct Kinds {
    S32 k[8];
};
struct Owner {
    char pad0[0xc];
    GP(void) skeleton;
};
struct Instance {
    GP(void) vt;
    GP(Model) model;
    GP(Owner) owner;
    GP(Entry) entries;
    GP(Ref) refs;
    GP(VertexBuffer) buffers;
    GP(Strip) strips;
    GP(S32) f1c;
    GP(S32) f20;
    GP(S32) f24;
    char pad28[0x1c];
    S32 f44;
    GP(void) f48;
    U8 f4c;
};
extern "C" {
VertexBuffer* fn_802C0BCC(VertexBuffer*);   // constructors
Strip* ProcModel__Construct(Strip*);
int VertexBufferRef__Create(VertexBuffer*, int, int, S32*);
void fn_802C0C7C(VertexBuffer*);
void fn_802C0E3C(VertexBuffer*);
int ProcModel__AllocateGeometry(Strip*, int);
unsigned short fn_802B874C();
unsigned short fn_802B8728();
unsigned short fn_802B871C();
void fn_802BDD70(Strip*, int, int, int, int, int, int, int);
void fn_802BDD68(Strip*, VertexBuffer*);
void fn_802BDA0C(Strip*, U16*, unsigned short);
int Skeleton__GetBoneById(void*, int);
int SoftBodyParams__Acquire(Instance*, char*, int);
void fn_8027B60C(Instance*, Vertex*, int);
extern char lbl_80384488[], lbl_803D61C4[];
}
// What new T[n] does for a class with a destructor: the count sits 8 bytes before the first element.
static inline VertexBuffer* NewBuffers(int n)
{
    VertexBuffer* a = (VertexBuffer*)(PORT_NEW_ARR(char, n * sizeof(VertexBuffer) + 8) + 8);
    PORT_F(S32, a, -8) = n;
    VertexBuffer* e = a;
    int left = n - 1;
    if (n != 0) {
        do {
            fn_802C0BCC(e);
            e++;
        } while (left-- != 0);
    }
    return a;
}
static inline Strip* NewStrips(int n)
{
    Strip* a = (Strip*)(PORT_NEW_ARR(char, n * sizeof(Strip) + 8) + 8);
    PORT_F(S32, a, -8) = n;
    Strip* e = a;
    int left = n - 1;
    if (n != 0) {
        do {
            ProcModel__Construct(e);
            e++;
        } while (left-- != 0);
    }
    return a;
}
// Model instance constructor: a vertex buffer and a strip object per mesh, then per model vertex the list of buffer vertices made from it.
extern "C" Instance* fn_8027937C(Instance* self, Model* m, Owner* owner, void* b, int c)
{
    self->owner = owner;
    self->vt = lbl_80384488;
    self->model = m;
    self->buffers = NewBuffers(self->model->meshCount);
    self->strips = NewStrips(self->model->meshCount);
    int total = 0;
    unsigned i, j, k;
    for (i = 0; i < self->model->meshCount; i++) {
        unsigned n = self->model->meshes[i].vertCount;
        unsigned layers = self->model->meshes[i].shape->layerCount;
        total += n;
        PORT_TEMP0(Kinds, kinds);
        for (j = 0; j < 8; j++) {
            kinds.k[j] = j < layers ? 2 : 0;
        }
        VertexBufferRef__Create(&self->buffers[i], n, 3, kinds.k);
        fn_802C0C7C(&self->buffers[i]);
        for (j = 0; j < n; j++) {
            Buffer* b = self->buffers[i].buf;
            *(S32*)(b->data + (j * b->stride + b->colorOffset)) = -1;
            for (k = 0; k < layers; k++) {
                Buffer* b = self->buffers[i].buf;
                *(TexCoord*)(b->data + (j * b->stride + b->coordOffset[k])) = self->model->meshes[i].coords[j * layers + k];
            }
        }
        fn_802C0E3C(&self->buffers[i]);
        ProcModel__AllocateGeometry(&self->strips[i], 0);
        self->strips[i].Set(self->model->f20, self->model->f24);
        for (j = 0; j < layers; j++) {
            Shape* s = self->model->meshes[i].shape;
            Layer* l = &s->layers[j];
            short tex = l->texture;
            if (fn_802B874C()) {
                if (l->texture == fn_802B8728()) tex = fn_802B871C();
            }
            fn_802BDD70(&self->strips[i], j, tex, l->b2, l->b4, l->b5, l->b6, l->b3);
        }
        fn_802BDD68(&self->strips[i], &self->buffers[i]);
        int start = 0;
        for (j = 0; j < self->model->meshes[i].stripCount; j++) {
            int end = self->model->meshes[i].stripEnds[j];
            fn_802BDA0C(&self->strips[i], &self->model->meshes[i].indices[start], end - start);
            start = end;
        }
    }
    self->refs = PORT_NEW_ARR(Ref, total);
    self->entries = new Entry[self->model->vertCount];
    int used = 0;
    for (i = 0; i < self->model->vertCount; i++) {
        self->entries[i].refs = &self->refs[used];
        used += self->model->verts[i].countA + self->model->verts[i].countB;
        if ((self->model->verts[i].flags & 2) && self->model->verts[i].bone != 0xff && self->owner->skeleton) self->entries[i].bone = Skeleton__GetBoneById(self->owner->skeleton, self->model->verts[i].bone);
        else self->entries[i].bone = 0;
    }
    for (i = 0; i < self->model->meshCount; i++) {
        for (j = 0; j < self->model->meshes[i].vertCount; j++) {
            int v = self->model->meshes[i].verts[j];
            if (!(v & 0x8000)) {
                self->entries[v].refs->vb = &self->buffers[i];
                self->entries[v].refs->vertex = j;
                self->entries[v].refs++;
            }
        }
    }
    for (i = 0; i < self->model->meshCount; i++) {
        for (j = 0; j < self->model->meshes[i].vertCount; j++) {
            int v = self->model->meshes[i].verts[j];
            if (v & 0x8000) {
                v &= 0x7fff;
                self->entries[v].refs->vb = &self->buffers[i];
                self->entries[v].refs->vertex = j;
                self->entries[v].refs++;
            }
        }
    }
    for (i = 0; i < self->model->vertCount; i++) self->entries[i].refs -= self->model->verts[i].countA + self->model->verts[i].countB;
    if (self->model->count2a) self->f1c = PORT_NEW_ARR(S32, self->model->count2a);
    else self->f1c = 0;
    if (self->model->count2c) self->f20 = PORT_NEW_ARR(S32, self->model->count2c);
    else self->f20 = 0;
    if (self->model->count2e) self->f24 = PORT_NEW_ARR(S32, self->model->count2e);
    else self->f24 = 0;
    self->f4c = 3;
    self->f44 = SoftBodyParams__Acquire(self, self->model->name, c);
    fn_8027B60C(self, &self->model->verts[0], 0);
    for (i = 0; i < self->model->vertCount; i++) fn_8027B60C(self, &self->model->verts[i], 1);
    if (b) self->f48 = b;
    else self->f48 = lbl_803D61C4;
    return self;
}
