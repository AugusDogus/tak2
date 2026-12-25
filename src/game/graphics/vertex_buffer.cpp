// Vertex buffers: their layout, their data and the copy that is made while the GPU may still read the old data. After them
// the constant shapes of the renderer and small functions that its other files share.
#define OWNS_802BED14
#include "game/functions.h"
#include "game/array.h"
#include "game/camera.h"
#include "game/gfx.h"

inline void* operator new(unsigned, void* p) { return p; }

// GXVtxDescList with its length, filled while a display list is built.
struct VertexDescList {
    struct {
        S32 attribute;
        S32 type;
    } entries[27];
    S32 count;                          // 0xD8
};

// The arrays of a Frustum that have constructors. A Frustum of its own would make a second constructor in this file.
struct FrustumArrays {
    struct PlaneItem { F32 value[4]; PlaneItem() {} };
    PlaneItem local[8];
    PlaneItem world[8];
    Vec3f corners[8];
    Vec3f skyCorners[4];

    FrustumArrays() {}
};
OFFSET_CHECK(FrustumArrays, skyCorners, 0x160);

extern "C" {
extern Vec3f lbl_803DA594[4];           // corners of the unit square
extern Vec2f lbl_803DA5C4[4];           // their texture coordinates
extern Vec3f lbl_803DA624[12];          // unit circle in the xy plane, in steps of 30 degrees

void DCFlushRange(void* data, int size);

VertexBuffer* VertexBuffer__ctor(VertexBuffer* self);
void VertexBuffer__dtor(VertexBuffer* self, int flags);
int VertexBuffer__Configure(VertexBuffer* self, int count, unsigned mask, const U32* texCoordTypes);
int VertexBuffer__SetLayout(VertexBuffer* self, unsigned mask, const U32* texCoordTypes);
}

// Frees p once the GPU is done with the frame that is built now.
static inline void AddFreeBlock(FrameMemory* memory)
{
    memory->current = new DeferredFrees;
    MemDebugStub(memory->current);
    memory->frees.AddHead(memory->current);
}
static inline void FreeAfterFrame(FrameMemory* memory, void* p)
{
    if (!memory->current) AddFreeBlock(memory);
    if (!memory->current->Add(p)) {
        AddFreeBlock(memory);
        memory->current->Add(p);
    }
}

extern "C" {
// Constructor of VertexBufferRef.
VertexBufferRef* VertexBufferRef__ctor(VertexBufferRef* self)
{
    self->buffer = 0;
    return self;
}

// Destructor of VertexBufferRef; the swooshes are only one of its users.
void SwooshStreak__DestroyResource(VertexBufferRef* self, int flags)
{
    if (self->buffer) VertexBuffer__dtor(self->buffer, 3);
    if (flags & 1) delete self;
}

// Makes a buffer for `count` vertices. The arguments are those of VertexBuffer__Configure. Nothing is returned.
int VertexBufferRef__Create(VertexBufferRef* self, int count, unsigned mask, const U32* texCoordTypes)
{
    VertexBuffer* buffer = VertexBuffer__ctor((VertexBuffer*)Heap_New(sizeof(VertexBuffer)));
    self->buffer = buffer;
    VertexBuffer__Configure(buffer, count, mask, texCoordTypes);
}

// Call before the vertices are changed. If the GPU may be reading them, the buffer gets a copy of the data; the old data is
// freed after the frame.
void VertexBufferRef__BeginWrite(VertexBufferRef* self)
{
    if (self->buffer->data == 0 || self->buffer->drawn != 0) {
        char* data = (char*)MemAlloc(self->buffer->size, 8);
        if (self->buffer->data) {
            memcpy(data, self->buffer->data, self->buffer->size);
            FreeAfterFrame(lbl_8040586C, self->buffer->data);
        }
        self->buffer->data = data;
        self->buffer->drawn = 0;
    }
}

// Call after the vertices were changed: writes them from the cache to memory.
void VertexBufferRef__Flush(VertexBufferRef* self)
{
    DCFlushRange(self->buffer->data, self->buffer->size);
}

// Constructor of VertexBuffer.
VertexBuffer* VertexBuffer__ctor(VertexBuffer* self)
{
    int none = -1;
    int zero = 0;
    self->data = (char*)zero;
    self->normalOffset = none;
    self->colorOffset = none;
    self->color2Offset = none;
    self->texCoordOffset[0] = none;
    self->texCoordOffset[1] = none;
    self->texCoordOffset[2] = none;
    self->texCoordOffset[3] = none;
    self->texCoordOffset[4] = none;
    self->texCoordOffset[5] = none;
    self->texCoordOffset[6] = none;
    self->texCoordOffset[7] = none;
    self->drawn = zero;
    return self;
}

// Destructor of VertexBuffer.
void VertexBuffer__dtor(VertexBuffer* self, int flags)
{
    if (self->data) FreeAfterFrame(lbl_8040586C, self->data);
    if (flags & 1) PORT_DELETE(self);
}

// Sets the layout and the number of vertices. The data is allocated by VertexBufferRef__BeginWrite.
int VertexBuffer__Configure(VertexBuffer* self, int count, unsigned mask, const U32* texCoordTypes)
{
    VertexBuffer__SetLayout(self, mask, texCoordTypes);
    self->count = count;
    self->size = self->stride * count;
    return 1;
}

// Lays out a vertex: position, normal, first and second colour, then up to eight texture coordinates.
int VertexBuffer__SetLayout(VertexBuffer* self, unsigned mask, const U32* texCoordTypes)
{
    self->mask = mask;
    self->texCoordType[0] = texCoordTypes[0];
    self->texCoordType[1] = texCoordTypes[1];
    self->texCoordType[2] = texCoordTypes[2];
    self->texCoordType[3] = texCoordTypes[3];
    self->texCoordType[4] = texCoordTypes[4];
    self->texCoordType[5] = texCoordTypes[5];
    self->texCoordType[6] = texCoordTypes[6];
    self->texCoordType[7] = texCoordTypes[7];
    self->stride = sizeof(Vec3f);
    if (mask & 2) {
        self->normalOffset = sizeof(Vec3f);
        self->stride = 2 * sizeof(Vec3f);
    }
    if (mask & 1) {
        int offset = self->stride;
        self->colorOffset = offset;
        self->stride = offset + 4;
    }
    if (mask & 4) {
        int offset = self->stride;
        self->color2Offset = offset;
        self->stride = offset + 4;
    }
    self->texCoordCount = 0;
    for (int i = 0; i < 8; i++) {
        unsigned type = self->texCoordType[i];
        if (type & 1) {
            self->texCoordOffset[i] = self->stride;
            self->texCoordSize[i] = 1;
            self->stride += 4;
            self->texCoordCount++;
        }
        if (type & 2) {
            self->texCoordOffset[i] = self->stride;
            self->texCoordSize[i] = 2;
            self->stride += 8;
            self->texCoordCount++;
        }
        if (type & 4) {
            self->texCoordOffset[i] = self->stride;
            self->texCoordSize[i] = 3;
            self->stride += 12;
            self->texCoordCount++;
        }
        if (type & 8) {
            self->texCoordOffset[i] = self->stride;
            self->texCoordSize[i] = 4;
            self->stride += 16;
            self->texCoordCount++;
        }
    }
    self->frameSize = self->stride;
}

// Constructors of the renderer's global arrays, in the form of a compiler-made function: they run for priority 0xFFFF.
void fn_802C120C(int construct, int priority)
{
    if (priority != 0xFFFF || !construct) return;
    Vec3f* corner = lbl_803DA594;
    corner->Set(0.0f, 0.0f, 0.0f); corner++;
    corner->Set(1.0f, 0.0f, 0.0f); corner++;
    corner->Set(1.0f, 1.0f, 0.0f); corner++;
    corner->Set(0.0f, 1.0f, 0.0f);
    Vec2f* uv = lbl_803DA5C4;
    uv->Set(0.0f, 0.0f); uv++;
    uv->Set(1.0f, 0.0f); uv++;
    uv->Set(1.0f, 1.0f); uv++;
    uv->Set(0.0f, 1.0f);
    Vec3f* point = lbl_803DA624;
    point->Set(1.0f, 0.0f, 0.0f); point++;
    point->Set(0.866f, 0.5f, 0.0f); point++;
    point->Set(0.5f, 0.866f, 0.0f); point++;
    point->Set(0.0f, 1.0f, 0.0f); point++;
    point->Set(-0.5f, 0.866f, 0.0f); point++;
    point->Set(-0.866f, 0.5f, 0.0f); point++;
    point->Set(-1.0f, 0.0f, 0.0f); point++;
    point->Set(-0.866f, -0.5f, 0.0f); point++;
    point->Set(-0.5f, -0.866f, 0.0f); point++;
    point->Set(-0.0f, -1.0f, 0.0f); point++;
    point->Set(0.5f, -0.866f, 0.0f); point++;
    point->Set(0.866f, -0.5f, 0.0f);
    for (int i = 0; i < 32; i++) {}     // the debug lines, lbl_803DA6B4, whose constructor is empty
}

// Copies a matrix and returns the copy.
Mtx44* Mtx44__Copy2(Mtx44* to, const Mtx44* from)
{
    to->m[0][0] = from->m[0][0];
    to->m[0][1] = from->m[0][1];
    to->m[0][2] = from->m[0][2];
    to->m[0][3] = from->m[0][3];
    to->m[1][0] = from->m[1][0];
    to->m[1][1] = from->m[1][1];
    to->m[1][2] = from->m[1][2];
    to->m[1][3] = from->m[1][3];
    to->m[2][0] = from->m[2][0];
    to->m[2][1] = from->m[2][1];
    to->m[2][2] = from->m[2][2];
    to->m[2][3] = from->m[2][3];
    to->m[3][0] = from->m[3][0];
    to->m[3][1] = from->m[3][1];
    to->m[3][2] = from->m[3][2];
    to->m[3][3] = from->m[3][3];
    return to;
}

// Constructor of Frustum: only the empty loops over its planes and corners are left.
void Frustum__ctor(Frustum* frustum)
{
    new (frustum) FrustumArrays;
}

// Empties the list: every attribute becomes GX_VA_NULL.
void VertexDescList__Clear(VertexDescList* list)
{
    for (int i = 0; i < 27; i++) {
        list->entries[i].attribute = 0xFF;
        list->entries[i].type = 0;
    }
    list->count = 0;
}

// Frees the display list of a ProcModel after the frame.
void ProcModel__QueueFreeGeometry(ProcGeometry* geometry)
{
    if (geometry->displayList != 0) {
        FreeAfterFrame(lbl_8040586C, geometry->displayList);
        geometry->displayList = 0;
    }
}

// The block that contains a texture id. An id above the last block gives the address after the blocks.
TexBindBlock* TexBind__FindBlock(TexBindTable* table, unsigned id)
{
    TexBindBlock* block = table->blocks;
    for (int n = 30; n; n--) {
        if (id <= (unsigned short)(block->first + 99)) return block;
        block++;
    }
    if (!block) return 0;
    return block;
}

// Runs the constructors above when the game starts; the table of constructors names it.
void fn_802C161C()
{
    fn_802C120C(1, 0xFFFF);
}
}
