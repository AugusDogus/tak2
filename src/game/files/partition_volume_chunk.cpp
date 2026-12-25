// Loaders of two chunk types of the .dbl files: the partition volumes and the lights.
#define OWNS_80284100
#include "game/functions.h"
#include "game/files.h"

extern "C" {

// Chunk kChunkPartitionVolumes. The volumes refer to the scene tree of the same name, which has to be loaded before them.
int PartitionVolume__LoadChunk(DatabaseTable* table, DatabaseChunk* chunk, GP(DatabaseTable)* out, S32* size)
{
    int tree = Database__FindInCurrentFile(kChunkSceneTree, Database__GetObjectName(chunk), 0);
    if (!tree) return 0;
    Database__FixupPointerArray(table);
    for (int i = 0; i < table->count; i++) PartitionVolume__Fixup(dblGetItem(table, i), (void*)tree, table);
    chunk->flags &= ~kChunkDiscard;
    *out = table;
    *size = chunk->size;
    return 1;
}

// Chunk 0x200, the lights of a level: only the item table is relocated.
int SceneLights__LoadChunk(DatabaseTable* table, DatabaseChunk* chunk, GP(DatabaseTable)* out, S32* size)
{
    Database__FixupPointerArray(table);
    chunk->flags &= ~kChunkDiscard;
    *out = table;
    *size = chunk->size;
    return 1;
}

}
