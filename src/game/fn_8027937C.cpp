// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=0 PPC_RET=fn_801BB95C=0x93000000 PPC_POKE=0x92100030=0x2,0x92100028=0x20001,0x9210002c=0x10001,0x92100018=0x92101000,0x92100004=0x92107000,0x92101000=0x92102000,0x92101004=0x92103000,0x92101008=0x92104000,0x9210100c=0x92105000,0x92101010=0x92106000,0x92101014=0x30001,0x92102004=0x2000000,0x92103000=0x10000,0x92103004=0x80010002,0x92101018=0x92102100,0x9210101c=0x92103100,0x92101020=0x92104000,0x92101024=0x92105000,0x92101028=0x92106000,0x9210102c=0x30001,0x92102104=0x2000000,0x92103100=0x10000,0x92103104=0x80010002,0x92105000=0x20003,0x9210700c=0x20001,0x92107018=0x5020000,0x92107028=0x20001,0x92107034=0x5020000,0x93000008=0x92300000,0x9300000c=0x92300100,0x92300024=0x10,0x9230002c=0x92310000,0x92300038=0x0,0x92300044=0x0,0x92300048=0x8,0x9230004c=0x10,0x92300124=0x10,0x9230012c=0x92310000,0x92300138=0x0,0x92300144=0x0,0x92300148=0x8,0x9230014c=0x10,0x9220000c=0x92400000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=0x5000 PPC_RET=fn_801BB95C=0x93000000 PPC_POKE=0x92100030=0x2,0x92100028=0x20001,0x9210002c=0x10001,0x92100018=0x92101000,0x92100004=0x92107000,0x92101000=0x92102000,0x92101004=0x92103000,0x92101008=0x92104000,0x9210100c=0x92105000,0x92101010=0x92106000,0x92101014=0x30001,0x92102004=0x2000000,0x92103000=0x10000,0x92103004=0x80010002,0x92101018=0x92102100,0x9210101c=0x92103100,0x92101020=0x92104000,0x92101024=0x92105000,0x92101028=0x92106000,0x9210102c=0x30001,0x92102104=0x2000000,0x92103100=0x10000,0x92103104=0x80010002,0x92105000=0x20003,0x9210700c=0x20001,0x92107018=0x5020000,0x92107028=0x20001,0x92107034=0x5020000,0x93000008=0x92300000,0x9300000c=0x92300100,0x92300024=0x10,0x9230002c=0x92310000,0x92300038=0x0,0x92300044=0x0,0x92300048=0x8,0x9230004c=0x10,0x92300124=0x10,0x9230012c=0x92310000,0x92300138=0x0,0x92300144=0x0,0x92300148=0x8,0x9230014c=0x10,0x9220000c=0x92400000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=0 PPC_RET=fn_801BB95C=0x93000000,fn_802B874C=1,fn_802B8728=5,fn_802B871C=9 PPC_POKE=0x92100030=0x2,0x92100028=0x20001,0x9210002c=0x10001,0x92100018=0x92101000,0x92100004=0x92107000,0x92101000=0x92102000,0x92101004=0x92103000,0x92101008=0x92104000,0x9210100c=0x92105000,0x92101010=0x92106000,0x92101014=0x30001,0x92102004=0x2000000,0x92103000=0x10000,0x92103004=0x80010002,0x92101018=0x92102100,0x9210101c=0x92103100,0x92101020=0x92104000,0x92101024=0x92105000,0x92101028=0x92106000,0x9210102c=0x30001,0x92102104=0x2000000,0x92103100=0x10000,0x92103104=0x80010002,0x92105000=0x20003,0x9210700c=0x20001,0x92107018=0x5020000,0x92107028=0x20001,0x92107034=0x5020000,0x93000008=0x92300000,0x9300000c=0x92300100,0x92300024=0x10,0x9230002c=0x92310000,0x92300038=0x0,0x92300044=0x0,0x92300048=0x8,0x9230004c=0x10,0x92300124=0x10,0x9230012c=0x92310000,0x92300138=0x0,0x92300144=0x0,0x92300148=0x8,0x9230014c=0x10,0x9220000c=0x92400000
// ppcdiff-plain: off random 16-bit counts make the vertex loops run to the step limit; the steered runs build a small model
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
Strip* fn_802BD850(Strip*);
void fn_802C0C28(VertexBuffer*, int, int, S32*);
void fn_802C0C7C(VertexBuffer*);
void fn_802C0E3C(VertexBuffer*);
int fn_802BD944(Strip*, int);
unsigned short fn_802B874C();
unsigned short fn_802B8728();
unsigned short fn_802B871C();
void fn_802BDD70(Strip*, int, int, int, int, int, int, int);
void fn_802BDD68(Strip*, VertexBuffer*);
void fn_802BDA0C(Strip*, U16*, unsigned short);
int fn_802AD9D8(void*, int);
int fn_80280FA8(Instance*, char*, int);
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
            fn_802BD850(e);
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
        fn_802C0C28(&self->buffers[i], n, 3, kinds.k);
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
        fn_802BD944(&self->strips[i], 0);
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
        if ((self->model->verts[i].flags & 2) && self->model->verts[i].bone != 0xff && self->owner->skeleton) self->entries[i].bone = fn_802AD9D8(self->owner->skeleton, self->model->verts[i].bone);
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
    self->f44 = fn_80280FA8(self, self->model->name, c);
    fn_8027B60C(self, &self->model->verts[0], 0);
    for (i = 0; i < self->model->vertCount; i++) fn_8027B60C(self, &self->model->verts[i], 1);
    if (b) self->f48 = b;
    else self->f48 = lbl_803D61C4;
    return self;
}
