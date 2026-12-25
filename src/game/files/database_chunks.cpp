// The .dbl loader's read buffer, and the item tables in the chunks.
#define OWNS_802756BC
#include "game/functions.h"
#include "game/files.h"
#include "game/array.h"

extern "C" {
extern S32 lbl_80406070;            // the file has the other byte order

void Database__DiscardBufferBytes(int size);
void Database__SkipBufferBytes(int size);
void Database__FixupPointerArray(DatabaseTable* table);
}

static inline U32 Swapped(U32 v)
{
    U32 r;
    char* from = (char*)&v;
    char* to = (char*)&r;
    to[0] = from[3];
    to[1] = from[2];
    to[2] = from[1];
    to[3] = from[0];
    return r;
}
static inline char* Bytes(U16& v) { return (char*)&v; }
static inline void Swap(U16& x)
{
    U16 v = x;
    U16 r;
    char* from = Bytes(v);
    char* to = Bytes(r);
    to[0] = from[1];
    to[1] = from[0];
    x = r;
}
static inline void Swap(S32& x) { x = Swapped(x); }

extern "C" {

// Takes the next chunk header out of the buffer into lbl_803D6DE0.chunk. *data is the chunk's data.
int Database__ReadObjectHeader(GP(char)* data)
{
    DatabaseChunk* chunk = (DatabaseChunk*)lbl_803D6DE0.cur;
    if (lbl_80406070) {
        Swap(chunk->type);
        Swap(chunk->flags);
        Swap(chunk->size);
        Swap(chunk->unk_008);
    }
    unsigned size;
    if (chunk->flags & kChunkAligned) size = chunk->flags & kChunkNamed ? 0x40 : 0x20;
    else size = chunk->flags & kChunkNamed ? 0x2A : 0xA;
    memcpy(&lbl_803D6DE0.chunk, chunk, size);
    if (!(lbl_803D6DE0.flags & kDbFileKeepAlignment) || (size & 0xA)) Database__DiscardBufferBytes(size);
    else Database__SkipBufferBytes(size);
    *data = lbl_803D6DE0.cur;
    return 1;
}

// Goes on to the next chunk: drops the data of the current one, or leaves it in the buffer.
void Database__FinishChunk(char*)
{
    DBFileMgr* mgr = &lbl_803D6DE0;
    if (mgr->chunk.flags & kChunkDiscard) Database__DiscardBufferBytes(mgr->chunk.size);
    else Database__SkipBufferBytes(mgr->chunk.size);
}

// Removes bytes at the read position. A compact buffer moves the rest down and can give back its end.
void Database__DiscardBufferBytes(int size)
{
    DBFileMgr* mgr = &lbl_803D6DE0;
    if (lbl_803D6DE0.flags & kDbFileCompact) {
        memcpy(mgr->cur, mgr->cur + size, mgr->available - size);
        DCStoreRangeNoSync(mgr->cur, mgr->available - size);
        if (lbl_803D6DE0.flags & kDbFileShrink) {
            int used = (mgr->cur - mgr->data) + (mgr->available - size);
            if (used) MemResize(mgr->data, used);
        }
    } else {
        mgr->cur += size;
    }
    lbl_803D6DE0.available -= size;
}

// Moves the read position and keeps the bytes in the buffer.
void Database__SkipBufferBytes(int size)
{
    DBFileMgr* mgr = &lbl_803D6DE0;
    mgr->cur += size;
    mgr->available -= size;
}

// Ends a load. `keep`: the buffer belongs to the caller. `empty`: nothing in it is used, so it is freed.
// Otherwise it is cut to the part in use.
int Database__FinishLoadBuffer(int empty, int keep)
{
    if (keep) {
        lbl_803D6DE0.data = 0;
    } else if (empty == 1) {
        DBFileMgr* mgr = &lbl_803D6DE0;
        if (mgr->data) MemFree(mgr->data);
        mgr->data = 0;
    } else {
        DBFileMgr* mgr = &lbl_803D6DE0;
        if (!(mgr->flags & kDbFileShrink)) MemResize(mgr->data, mgr->cur - mgr->data);
    }
    return 1;
}

// Loader of the chunks 0x83 to 0x85 and 0x88 to 0x8B: a table that stays in the buffer.
int Database__LoadPointerTableChunk(DatabaseTable* table, DatabaseChunk* chunk, GP(DatabaseTable)* out, S32* size)
{
    Database__FixupPointerArray(table);
    chunk->flags &= ~kChunkDiscard;
    *out = table;
    *size = chunk->size;
    return 1;
}

// Turns the offsets of a pointer table into addresses.
void Database__FixupPointerArray(DatabaseTable* table)
{
    if (table->flags & kTablePointers) {
        table->flags |= kTableRelocated;
        for (U16 i = 0; i < table->count; i++) table->offsets[i] = (int)table + table->offsets[i];
    }
}

// The same for a table with the other byte order.
void Database__SwapAndFixupPointerArray(DatabaseTable* table)
{
    Swap(table->count);
    Swap(table->flags);
    if (table->flags & kTablePointers) {
        table->flags |= kTableRelocated;
        for (U16 i = 0; i < table->count; i++) table->items[i] = (char*)table + Swapped(table->offsets[i]);
    }
}

// Item of a table; only the low 24 bits of the index count.
void* dblGetItem(DatabaseTable* table, int index)
{
    if (!table) return 0;
    index &= 0xFFFFFF;
    switch (table->flags & (kTablePointers | kTableRecords)) {
    case kTablePointers:
        return table->items[index];
    case kTableRecords: {
        int header = 8;
        if (table->flags & kTableAligned) header = 16;
        return (char*)table + header + index * table->stride;
    }
    default:
        return 0;
    }
}

}
