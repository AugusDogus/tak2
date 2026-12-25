// Data of the .dbl databases: the loader of compiled scripts, freeing of skeletons, access to the items of a chunk,
// and the start and reset of the registry of loaded objects.
#define OWNS_802720D4
#include "game/functions.h"
#include "game/files.h"
#include "game/list.h"
#include "game/model.h"
#include "game/script.h"

enum {
    kChunkSurfaceTypes = 0x83,      // names of the surface types
    kScriptMagic = 0xFEEDBEEF
};

extern "C" {
extern S32 gVirtualPool[];          // the heap in virtual memory
int OSDisableInterrupts();
void OSRestoreInterrupts(int enabled);
void OSDisableScheduler();
void OSEnableScheduler();
void* memset(void*, int, unsigned);
void* CopyBytes(void*, const void*, unsigned) asm("memcpy");
}

// Reverse the bytes of a word: scripts are stored little-endian.
static inline U32 SwapWord(U32 value) {
    U32 result;
    U8* from = (U8*)&value;
    U8* to = (U8*)&result;
    to[0] = from[3];
    to[1] = from[2];
    to[2] = from[1];
    to[3] = from[0];
    return result;
}
static inline float SwapFloat(float value) {
    F32 result;
    U8* from = (U8*)&value;
    U8* to = (U8*)&result;
    to[0] = from[3];
    to[1] = from[2];
    to[2] = from[1];
    to[3] = from[0];
    return result;
}
static inline void Swap(U32& x) { x = SwapWord(x); }
static inline void Swap(S32& x) { x = SwapWord(x); }
static inline void Swap(F32& x) { x = SwapFloat(x); }

// Turns an offset from the start of the script into a pointer.
#define RELOCATE(T, x) (x) = (T*)((char*)script + (U32)(x))

extern "C" {
// Loads a compiled script (chunk types 0x25 and 0x26): moves it to virtual memory if there is room, converts the byte
// order and turns the offsets into pointers. A chunk without the magic number is only converted. Always 1.
int Database__LoadScript(ts_Script* script, DatabaseChunk* chunk, GP(ts_Script)* out, S32* outSize) {
    int enabled = OSDisableInterrupts();
    OSDisableScheduler();
    OSRestoreInterrupts(enabled);
    int previousPool = MemPool__SetCurrent(gVirtualPool[0]);
    ts_Script* copy = (ts_Script*)MemAlloc(chunk->size, 8);
    MemPool__SetCurrent(previousPool);
    enabled = OSDisableInterrupts();
    OSEnableScheduler();
    OSRestoreInterrupts(enabled);
    if (copy) {
        CopyBytes(copy, script, chunk->size);
        script = copy;
    }
    *out = script;
    *outSize = chunk->size;
    U32* words = (U32*)script;
    for (U32 i = 0; i < sizeof(ts_Script) / 4; i++) Swap(words[i]);
    U32 i;
    if (script->magic == kScriptMagic) {
        U32 codeWords = script->codeSize >> 2;
        U32* code = (U32*)((char*)script + (U32)script->code);
        for (i = 0; i < codeWords; i++) Swap(code[i]);
        RELOCATE(S32, script->code);
        if (script->imports) {
            RELOCATE(ts_Import, script->imports);
            for (i = 0; i < (U32)script->importCount; i++) {
                Swap(script->imports[i].nameHash);
                Swap(script->imports[i].unk_4);
            }
        }
        if (script->vars) {
            RELOCATE(ts_VarDef, script->vars);
            for (i = 0; i < script->varCount; i++) {
                Swap(script->vars[i].initial);
                Swap(script->vars[i].unk_4);
                Swap(script->vars[i].type);
                Swap(script->vars[i].nameHash);
                Swap(script->vars[i].unk_8);
            }
        }
        if (script->stringCount == 0) {
            script->strings = 0;
            script->stringText = 0;
        } else {
            RELOCATE(S32, script->strings);
            RELOCATE(char, script->stringText);
            for (i = 0; i < script->stringCount; i++) {
                Swap(script->strings[i]);
                script->strings[i] = (U32)script->stringText + script->strings[i];
            }
        }
        // The initial value of a string variable is the index of the string, -1 for none.
        for (i = 0; i < script->varCount; i++) {
            if (script->vars[i].type == TS_STRING) {
                S32& index = (S32&)script->vars[i].initial;
                if (index != -1) index = script->strings[index];
                else index = 0;
            }
        }
        if (script->labels) {
            RELOCATE(U32, script->labels);
            RELOCATE(char, script->labelText);
            for (i = 0; i < script->labelCount; i++) {
                Swap(script->labels[i]);
                script->labels[i] = (U32)script->labelText + script->labels[i];
            }
        }
    } else {
        for (i = sizeof(ts_Script) / 4; i < (U32)chunk->size >> 2; i++) Swap(words[i]);
    }
    if (copy) chunk->flags |= kChunkDiscard;
    else chunk->flags &= ~kChunkDiscard;
    return 1;
}

// Frees the skeleton of an instance with its bones and bone groups. 0 if one of the blocks cannot be freed.
int RenderInstance__FreeInstanceData(Instance* self) {
    Skeleton* skeleton = self->skeleton;
    if (skeleton) {
        int ok = MemFree(skeleton->groups);
        int freed = MemFree(skeleton->bones);
        ok = (ok != 0) & (freed != 0);
        freed = MemFree(skeleton);
        ok = (ok != 0) & (freed != 0);
        self->skeleton = 0;
        return ok;
    }
    return 1;
}

// Frees the skeleton of a model, except of a SecondaryModel or when flag 1 is set.
int Database__FreeObjectData(Model* model) {
    if (model && model->type != kObjectSecondaryModel && model->skeleton && !(model->flags & 1)) {
        int ok = MemFree(model->skeleton);
        model->skeleton = 0;
        return ok;
    }
    return 1;
}

// Number of items in the chunk of this type and name (0 for any name), 0 if there is none.
int Database__GetTypedObjectCount(DatabaseFile* database, int type, const char* name) {
    DatabaseTable* table = (DatabaseTable*)dblFindSection((U16)type, name, database, 0);
    int count;
    if (!table) count = 0;
    else count = table->count;
    return count;
}

// Item of the chunk of this type and name, 0 if there is no such chunk.
void* Database__GetTypedArrayElement(DatabaseFile* database, int index, unsigned type, const char* name) {
    DatabaseTable* table = (DatabaseTable*)dblFindSection((U16)type, name, database, 0);
    if (!table) return 0;
    return dblGetItem(table, index);
}

// Number of surface types in the database.
int Database__GetSurfaceTypeCount(DatabaseFile* database) {
    return Database__GetTypedObjectCount(database, kChunkSurfaceTypes, 0);
}

// Name of a surface type.
char* Database__GetSurfaceTypeName(DatabaseFile* database, int index) {
    return (char*)Database__GetTypedArrayElement(database, index, kChunkSurfaceTypes, 0);
}

// Called when no free record is left. Empty in this build.
void Database__OutOfRecords() {}

// Sets up the registry with pools for this many objects and records.
void Database__Initialize(int objects, int records) {
    memset(&lbl_803D6D58, 0, sizeof(Database));
    lbl_803D6D58.objectPoolSize = objects;
    lbl_803D6D58.objectPool = (DatabaseObjectEntry*)MemAlloc(objects * sizeof(DatabaseObjectEntry), 8);
    SList__Init(&lbl_803D6D58.freeObjects, 0);
    SList__LinkArray(&lbl_803D6D58.freeObjects, lbl_803D6D58.objectPool, lbl_803D6D58.objectPoolSize,
                     sizeof(DatabaseObjectEntry));
    SList__Init(&lbl_803D6D58.objects, 0);
    lbl_803D6D58.recordPoolSize = records;
    lbl_803D6D58.recordPool = (DatabaseRecord*)MemAlloc(records * sizeof(DatabaseRecord), 8);
    SList__Init(&lbl_803D6D58.freeRecords, 0);
    SList__LinkArray(&lbl_803D6D58.freeRecords, lbl_803D6D58.recordPool, lbl_803D6D58.recordPoolSize,
                     sizeof(DatabaseRecord));
    lbl_803D6D58.querySaved = 0;
    Database__ResetObjectQuery();
    Database__ResetRecordQuery();
}

// Ends the running searches over objects and records.
void Database__ResetQueries() {
    Database__ResetObjectQuery();
    Database__ResetRecordQuery();
}
}
