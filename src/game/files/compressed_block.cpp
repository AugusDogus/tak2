// Blocks of data packed with zlib, with a header that has the sizes and checksums.
#include "game/functions.h"
#include "game/files.h"
#include "zlib/zlib.h"

enum { kHeaderSize = 0x14 };        // of a CompressedBlock

extern "C" {
void Compress__Free(void* memory) {
    if (memory) MemFree(memory);
}

// The result is the packed size, 0 after an error.
unsigned Compress__DeflateBuffer(const void* source, void* dest, unsigned size, unsigned capacity) {
    uLongf packedSize = capacity;
    if (compress2((Bytef*)dest, &packedSize, (const Bytef*)source, size, Z_BEST_COMPRESSION) == Z_OK) return packedSize;
    return 0;
}

// The result is the unpacked size, 0 after an error.
int Compress__InflateBuffer(const void* source, void* dest, unsigned packedSize, unsigned capacity) {
    uLongf size = capacity;
    if (uncompress((Bytef*)dest, &size, (const Bytef*)source, packedSize) != Z_OK) return 0;
    return size;
}

// Packs `size` bytes into a block. The result is the size of the block with its header, also if the packing failed.
int Compress__PackBlock(void* source, int size, char* out, int capacity) {
    CompressedBlock* block = (CompressedBlock*)out;
    out += kHeaderSize;
    capacity -= kHeaderSize;
    unsigned packedSize = Compress__DeflateBuffer(source, out, size, capacity);
    memset(block, 0, kHeaderSize);
    *(S32*)block->magic = *(S32*)"CMP1";
    block->size = size;
    block->checksum = Hash__Buffer32(source, size, 0);
    block->packedSize = packedSize;
    block->packedChecksum = Hash__Buffer32(out, packedSize, 0);
    return packedSize + kHeaderSize;
}

// Unpacks a block. The result is dest; 0 after an error, and a wrong size or checksum of the unpacked data also frees dest.
void* Compress__UnpackBlock(CompressedBlock* block, void* dest) {
    char* data = block->data;
    if (memcmp(block, (void*)"CMP1", 4)) return 0;
    if (Hash__Buffer32(data, block->packedSize, 0) != block->packedChecksum) return 0;
    int size = Compress__InflateBuffer(data, dest, block->packedSize, block->size);
    if (size != block->size) {
        Compress__Free(dest);
        return 0;
    }
    static int count;           // goes up by 2 with each unpacked block, never read elsewhere
    if (++count) ++count;
    if (Hash__Buffer32(dest, size, 0) != block->checksum) {
        Compress__Free(dest);
        return 0;
    }
    return dest;
}

// 0 if the data is not a packed block.
int Compress__GetUnpackedSize(CompressedBlock* block) {
    if (!block) return 0;
    if (memcmp(block, (void*)"CMP1", 4)) return 0;
    return block->size;
}
}
