// ProcModel: a mesh that the game builds itself. Its triangle strips and layers, its display list, and drawing it.
#define OWNS_802BBDE4
#include "game/functions.h"
#include "game/array.h"
#include "game/gfx.h"

// Values of the graphics library.
enum { GX_VA_POS = 9, GX_VA_NRM = 10, GX_VA_CLR0 = 11, GX_VA_TEX0 = 13 };
enum { GX_INDEX16 = 3 };
enum { GX_VTXFMT0 = 0, GX_TRIANGLESTRIP = 0x98, GX_TRIANGLEFAN = 0xA0 };

// Bits of VertexBuffer::mask.
enum { kVertex_Color = 1, kVertex_Normal = 2 };
// Bit of ProcModel::mode: the runs of indices are fans, not strips.
enum { kProcModel_Fans = 1 };

// Display list that the GD functions write to.
struct GDLObj {
    U8* start;
    U32 length;
    U8* ptr;
    U8* top;
};

// Attributes of a vertex for GDSetVtxDescv, with the end mark.
struct VertexDesc {
    S32 attr, type;
};
struct VertexDescList {
    VertexDesc items[27];
    S32 count;                   // 0xD8

    VertexDescList() { VertexDescList__Clear(this); }
    void Add(int attr, int type)
    {
        if (count < 26) {
            items[count].attr = attr;
            items[count].type = type;
            count++;
        }
    }
};

struct Geometry;
extern "C" {
extern GDLObj* __GDCurrentDL;
extern Color lbl_804058E8;               // white
void Gfx__SetMaterialChannel(CGfxContext* context, int mode, Color* color);
TevMaterial* TevMaterialCache__Get(CGfxContext* context, Material* material, int environment, int owner);
void ProcModel__DrawWithTextureMatrices(ProcModel* self, const Mtx44* world, const Mtx44* view, const Mtx44* texture, int frame);
void ProcGeometry__BuildDisplayList(Geometry* geometry, VertexBuffer* vertices, int mode);
}

inline void CGfxContext::Load(TevMaterial* t)
{
    if (!tevLocked && current != t) {
        GXCallDisplayList(t, t->listSize);
        current = t;
    }
}

// Frees memory when the GPU is done with the frame.
static inline void NewFrees(FrameMemory* m)
{
    m->current = new DeferredFrees;
    MemDebugStub(m->current);
    m->frees.AddHead(m->current);
}
static inline void FreeLater(FrameMemory* m, void* p)
{
    if (!m->current) NewFrees(m);
    if (!m->current->Add(p)) {
        NewFrees(m);
        m->current->Add(p);
    }
}

// A strip as an element of an array.
struct StripRun : ProcStrip {
    StripRun() {}
    StripRun(const StripRun& o)
    {
        first = o.first;
        count = o.count;
    }
};

struct IndexArray : Array<U16> {
    IndexArray(int n) : Array<U16>(n) {}
    // Adds the indices of a strip and notes where they are.
    void AddRun(ProcStrip& run, const U16* from, unsigned n)
    {
        run.first = count;
        for (unsigned i = 0; i < n; i++) Add(from[i]);
        run.count = n;
    }
};

// ProcGeometry with its arrays.
struct Geometry {
    Array<StripRun> strips;
    IndexArray indices;                  // 0x18
    TevMaterial* materials[8];           // 0x30
    S16 textures[8];                     // 0x50
    U8 wrapS[8];                         // 0x60
    U8 wrapT[8];                         // 0x68
    U8 filter[8];                        // 0x70
    U8 blend[8];                         // 0x78
    void* displayList;                   // 0x80
    S32 displayListSize;                 // 0x84

    Geometry() : strips(30), indices(100)
    {
        displayList = 0;
        for (int i = 0; i < 8; i++) {
            materials[i] = 0;
            textures[i] = 0;
        }
    }
    ~Geometry()
    {
        strips.Free();
        indices.Free();
        ProcModel__QueueFreeGeometry(this);
    }
};
SIZE_CHECK(Geometry, 0x88);
OFFSET_CHECK(Geometry, materials, 0x30);
OFFSET_CHECK(Geometry, displayList, 0x80);

static inline Geometry* GetGeometry(ProcModel* m) { return (Geometry*)m->geometry; }

// The display list has to be built again.
static inline void DropDisplayList(Geometry* g)
{
    if (g->displayList) {
        FreeLater(lbl_8040586C, g->displayList);
        g->displayList = 0;
    }
}

ProcModel::ProcModel()
{
    geometry = 0;
    vertices = 0;
    unk_04 = 0;
    unk_08 = 0;
    layerCount = -1;
}

ProcModel::~ProcModel()
{
    delete (Geometry*)geometry;
}

// Allocates empty strips and layers. mode 1: triangle fans instead of strips.
extern "C" int ProcModel__AllocateGeometry(ProcModel* self, int mode)
{
    self->mode = mode;
    Geometry* g = new Geometry;
    self->geometry = (ProcGeometry*)g;
    return g != 0;
}

// Adds a strip and returns its number.
extern "C" int ProcModel__AddStrip(ProcModel* self, U16* indices, unsigned count)
{
    StripRun run;
    GetGeometry(self)->indices.AddRun(run, indices, count);
    GetGeometry(self)->strips.Add(run);
    DropDisplayList(GetGeometry(self));
    return GetGeometry(self)->strips.count - 1;
}

extern "C" void ProcModel__SetVertices(ProcModel* self, VertexBufferRef* vertices) { self->vertices = vertices; }

// Sets the texture of a layer and how it is drawn.
extern "C" void ProcModel__SetLayer(ProcModel* self, int layer, U16 texture, int tevMode, int wrapS, int wrapT, int filter, int blend)
{
    Material material;
    material.count = texture != 0;
    material.stages[0].texture = texture;
    material.stages[0].tevMode = tevMode;
    material.stages[0].wrapS = wrapS;
    material.stages[0].wrapT = wrapT;
    material.stages[0].filter = filter;
    material.stages[0].blendMode = blend;
    material.stages[0].flags = 0;
    self->geometry->materials[layer] = TevMaterialCache__Get(gGfxContext, &material, 0, 0);
    self->geometry->textures[layer] = texture;
    self->geometry->wrapS[layer] = wrapS;
    self->geometry->wrapT[layer] = wrapT;
    self->geometry->filter[layer] = filter;
    self->geometry->blend[layer] = blend;
}

// Removes all strips.
extern "C" void ProcModel__ClearStrips(ProcModel* self)
{
    GetGeometry(self)->strips.Free();
    GetGeometry(self)->indices.Free();
    DropDisplayList(GetGeometry(self));
}

// Replaces a strip. If the new one is longer, its indices go to the end of the index array; the count of a strip that gets
// shorter does not change.
extern "C" int ProcModel__ReplaceStrip(ProcModel* self, int strip, U16* indices, unsigned count)
{
    ProcStrip run = GetGeometry(self)->strips[strip];
    if (count <= (unsigned)run.count) {
        for (U16 i = 0; i < count; i++) GetGeometry(self)->indices[run.first + i] = indices[i];
    } else {
        ProcStrip added;
        GetGeometry(self)->indices.AddRun(added, indices, count);
        (ProcStrip&)GetGeometry(self)->strips[strip] = added;
    }
    DropDisplayList(GetGeometry(self));
    return strip;
}

// Draws the model for the scene, with texture coordinates that do not move.
void ProcModel::Draw(Instance*, const Mtx44* mtx, const Mtx44* view, float)
{
    Mtx44 texture[8];
    for (int i = 0; i < 8; i++) texture[i].SetIdentity();
    ProcModel__DrawWithTextureMatrices(this, mtx, view, texture, 0);
}

// A matrix that is copied as words, not as floats.
struct MatrixWords {
    U32 words[16];
};

// The stride of the vertex arrays, as the hardware takes it. It is equal to frameSize.
static inline U8 GetStride(const VertexBuffer* v) { return ((const U8*)&v->frameSize)[3]; }

// Draws all strips once for each textured layer. texture is a matrix per layer, frame the copy of the vertices to use.
// The original tests self->vertices only after it has used it.
extern "C" void ProcModel__DrawWithTextureMatrices(ProcModel* self, const Mtx44* world, const Mtx44* view, const Mtx44* texture, int frame)
{
    VertexBuffer* v = self->vertices->buffer;
    if (GetGeometry(self)->strips.count == 0 || !self->vertices) return;
    if (!GetGeometry(self)->displayList) ProcGeometry__BuildDisplayList(GetGeometry(self), v, self->mode);
    PORT_TEMP0(Mtx44, modelView);
    *(MatrixWords*)&modelView = *(const MatrixWords*)&(const Mtx44&)(*world * *view);
    RenderState__Change(kRenderState_CullMode, 2);
    TextureStageState__SelectStage(0);
    MatrixStack__Select(kMatrixStack_Texture);
    MatrixStack__Push();
    MatrixStack__Select(kMatrixStack_Model);
    MatrixStack__Push();
    MatrixStack__Load(&modelView);
    int channel = 0;
    if (RenderState__Get(kRenderState_Lighting) == 1 && (v->mask & kVertex_Normal)) channel = 2;
    if (v->mask & kVertex_Color) channel |= 1;
    Gfx__SetMaterialChannel(gGfxContext, channel, &lbl_804058E8);
    GXSetArray(GX_VA_POS, v->data + frame * v->frameSize, GetStride(v));
    GXSetArray(GX_VA_NRM, v->data + frame * v->frameSize + v->normalOffset, GetStride(v));
    GXSetArray(GX_VA_CLR0, v->data + frame * v->frameSize + v->colorOffset, GetStride(v));
    U32 layers = self->layerCount == -1 ? v->texCoordCount : self->layerCount;
    for (U32 i = 0; i < layers; i++) {
        if (v->texCoordType[i] && GetGeometry(self)->textures[i]) {
            GXSetArray(GX_VA_TEX0, v->data + frame * v->frameSize + v->texCoordOffset[i], GetStride(v));
            TextureStageState__SelectStage(0);
            MatrixStack__Select(kMatrixStack_Texture);
            MatrixStack__Load((void*)&texture[i]);
            RenderState__Change(kRenderState_BlendMode, GetGeometry(self)->blend[i]);
            TexBind__SetWrap(GetGeometry(self)->textures[i], GetGeometry(self)->wrapS[i], GetGeometry(self)->wrapT[i], 0);
            TexBind__SetFilter(GetGeometry(self)->textures[i], GetGeometry(self)->filter[i], 0);
            TexBind__Bind((U16)GetGeometry(self)->textures[i], 0, 0);
            gGfxContext->Load(GetGeometry(self)->materials[i]);
            GXCallDisplayList(GetGeometry(self)->displayList, GetGeometry(self)->displayListSize);
            v->drawn = 1;
        }
    }
    TextureStageState__SelectStage(0);
    MatrixStack__Select(kMatrixStack_Texture);
    MatrixStack__Pop();
    MatrixStack__Select(kMatrixStack_Model);
    MatrixStack__Pop();
}

// Sets how many layers are drawn, -1 for all of the vertex buffer.
extern "C" void ProcModel__SetLayerCount(ProcModel* self, int count) { self->layerCount = count; }

// Called when a display list does not fit: stops with an invalid instruction.
extern "C" void ProcModel__OnListOverflow()
{
    asm volatile(".long 1");
}

// Writing to the current display list.
static inline void CheckOverflow(unsigned size)
{
    if (__GDCurrentDL->ptr + size > __GDCurrentDL->top) GDOverflowed();
}
static inline void Put(U8 v) { *__GDCurrentDL->ptr++ = v; }
static inline void WriteU8(U8 v)
{
    CheckOverflow(1);
    Put(v);
}
static inline void WriteU16(U16 v)
{
    CheckOverflow(2);
    Put((U8)(v >> 8));
    Put((U8)(v & 0xFF));
}
static inline void WriteBegin(int primitive, int format, U16 count)
{
    WriteU8((U8)(primitive | format));
    WriteU16(count);
}
static inline void WriteIndex(U16 i) { WriteU16(i); }

// Builds the display list of a model. All attributes of a vertex have the same index.
extern "C" void ProcGeometry__BuildDisplayList(Geometry* geometry, VertexBuffer* vertices, int mode)
{
    int size = 0;
    int stripCount = geometry->strips.count;
    ProcStrip* strip = geometry->strips.data;
    for (int i = 0; i < stripCount; i++) {
        size += 3;
        int attributes = (vertices->mask & kVertex_Normal) ? 2 : 1;
        if (vertices->mask & kVertex_Color) attributes++;
        attributes++;
        int bytes = strip->count * 2;
        size += attributes * bytes;
        strip++;
    }
    PORT_TEMP0(VertexDescList, desc);
    size = (size + 0x7F) & ~0x1F;
    geometry->displayList = MemAlloc(size, 32);
    OSLockMutex(gGfxContext->mutex);
    PORT_TEMP0(GDLObj, list);
    GDInitGDLObj(&list, geometry->displayList, size);
    __GDCurrentDL = &list;
    GDSetOverflowCallback((void*)ProcModel__OnListOverflow);
    desc.Add(GX_VA_POS, GX_INDEX16);
    if (vertices->mask & kVertex_Normal) desc.Add(GX_VA_NRM, GX_INDEX16);
    if (vertices->mask & kVertex_Color) desc.Add(GX_VA_CLR0, GX_INDEX16);
    desc.Add(GX_VA_TEX0, GX_INDEX16);
    GDSetVtxDescv(&desc);
    strip = geometry->strips.data;
    for (int i = 0; i < geometry->strips.count; i++) {
        WriteBegin((mode & kProcModel_Fans) ? GX_TRIANGLEFAN : GX_TRIANGLESTRIP, GX_VTXFMT0, strip->count);
        for (U32 j = 0; j < (U32)strip->count; j++) {
            U16 index = geometry->indices[strip->first + j];
            WriteIndex(index);
            if (vertices->mask & kVertex_Normal) WriteIndex(index);
            if (vertices->mask & kVertex_Color) WriteIndex(index);
            WriteIndex(index);
        }
        strip++;
    }
    GDPadCurr32();
    GDFlushCurrToMem();
    geometry->displayListSize = __GDCurrentDL->ptr - __GDCurrentDL->start;
    OSUnlockMutex(gGfxContext->mutex);
}
