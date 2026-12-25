// Vertex buffers: their layout, their data and the copy that is made while the GPU may still read the old data.
#include "game/functions.h"
#include "game/gfx.h"
#include "game/gx.h"

extern "C" {
// Constructor of VertexBufferRef.
VertexBufferRef* VertexBufferRef__ctor(VertexBufferRef* self)
{
    self->buffer = 0;
    return self;
}

// Destructor of VertexBufferRef; the swooshes are only one of its users.
void VertexBufferRef__dtor(VertexBufferRef* self, int flags)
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
            gFrameMemory->Free(self->buffer->data);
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
    if (self->data) gFrameMemory->Free(self->data);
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
    if (mask & kVertex_Normal) {
        self->normalOffset = sizeof(Vec3f);
        self->stride = 2 * sizeof(Vec3f);
    }
    if (mask & kVertex_Color) {
        int offset = self->stride;
        self->colorOffset = offset;
        self->stride = offset + 4;
    }
    if (mask & kVertex_Color2) {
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
}
