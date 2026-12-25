// Loader of the .dbl databases: loading and unloading of files, the chunk types, and searches in the loaded files.
#define OWNS_80272E10
#include "game/functions.h"
#include "game/files.h"
#include "game/gfx.h"
#include "game/list.h"
#include "game/model.h"
#include "game/offset.h"
#include "game/path.h"
#include "game/sound.h"
#include "game/variables.h"

// Arguments of Database__AsyncLoadTask, at the start of its stack.
struct AsyncLoad {
    char name[0x100];
    GP(char) data;                  // 0x100
    S32 size;                       // 0x104
    S32 owner;                      // 0x108, given back to the callback
    S32 keepBuffer;                 // 0x10C
    GFN(void, callback, (int owner, DatabaseFile* file));   // 0x110
};
OFFSET_CHECK(AsyncLoad, callback, 0x110);

enum { kDatabaseVersion = 0x100 };

extern "C" {
extern S32 gVirtualPool[];                          // heap in virtual memory
extern GP(Task) lbl_80405F20;                       // the running task
extern S32 lbl_80406070;                            // the numbers in the file are little-endian
extern S32 lbl_804057E0;                            // 1 while a file is loaded, never read
int OSDisableInterrupts();
void OSRestoreInterrupts(int enabled);
void OSDisableScheduler();
void OSEnableScheduler();
void* CopyBytes(void* to, const void* from, unsigned size) asm("memcpy");  // the calls here have a prototype, unlike others

// The registry of objects, files/database_registry.cpp
int Database__RegisterObject(void* object, int kind);
int Database__RegisterRecord(void* object, int kind, char* data, int type, int flags, const char* name, int size);
void Database__UnloadType(void* object);
DatabaseFile* Database__FirstObject(int kind);
DatabaseFile* Database__NextObject();
char* Database__FindObjectByType(void* object, int type, const char* name, int id, U16* outType, GP(char)* outName,
                                 S32* outSize, S32* outId);
char* Database__NextRecord();
int Database__ComparePaths(const char* a, const char* b);

void DBFileMgr__UnloadAll(int force);
void DBFileMgr__ClearFlags(unsigned mask);
DatabaseFile* dblFind(const char* name);
char* dblFindSection(int type, const char* name, DatabaseFile* file, S32* outSize);
DatabaseFile* Database__ParseFile(const char* name, int keepBuffer, DatabaseChunkFilter filter, GP(char)* outFirst);
DatabaseFile* Database__CreateHandle(const char* name, char* data);
int Database__UnloadFile(DatabaseFile* file, int force);
void Database__FreeChunkData(void* data, U16 type);
int Database__PathSuffixMatches(const char* name, const char* path);
int Database__LoadFileBuffer(const char* name);
int Database__SetFileBuffer(char* data, int size);
int Database__ReadFileHeader();
void Database__AsyncLoadTask();
}

static inline S32 Swapped(S32 v) {
    S32 r;
    char* s = (char*)&v;
    char* d = (char*)&r;
    d[0] = s[3];
    d[1] = s[2];
    d[2] = s[1];
    d[3] = s[0];
    return r;
}
static inline float Swapped(float v) {
    F32 r;
    char* s = (char*)&v;
    char* d = (char*)&r;
    d[0] = s[3];
    d[1] = s[2];
    d[2] = s[1];
    d[3] = s[0];
    return r;
}
static inline void Swap(S32& x) { x = Swapped(x); }
static inline void Swap(F32& x) { x = Swapped(x); }

extern "C" {
// handlerCount: loaders of extra chunk types
void DBFileMgr__Initialize(int handlerCount) {
    int count = handlerCount;
    memset(&lbl_803D6DE0, 0, sizeof(DBFileMgr));
    lbl_803D6DE0.flags = kDbFileCompact;
    lbl_803D6DE0.error = 0;
    lbl_803D6DE0.data = 0;
    lbl_803D6DE0.unk_020 = 0;
    lbl_803D6DE0.unk_028 = 0;
    lbl_803D6DE0.firstFile = 0;
    lbl_803D6DE0.currentFile = 0;
    lbl_803D6DE0.afterChunk = 0;
    lbl_803D6DE0.unk_0A0 = 1;
    lbl_803D6DE0.handlerCount = count;
    lbl_803D6DE0.handlers = (DatabaseChunkHandler*)MemAlloc(count * sizeof(DatabaseChunkHandler), 8);
    memset(lbl_803D6DE0.handlers, 0, lbl_803D6DE0.handlerCount * sizeof(DatabaseChunkHandler));
}

// force: also the persistent files
void DBFileMgr__UnloadAll(int force) {
    for (DatabaseFile* file = Database__FirstObject(kObjectDatabaseFile); file; file = Database__NextObject()) Database__UnloadFile(file, force);
    DBFileMgr__ClearFlags(kDbFileLoadedOnly);
    TevMaterialCache__Clear(gGfxContext);
}

// Unloads all files and clears the manager.
void DBFileMgr__Shutdown() {
    DBFileMgr__UnloadAll(1);
    DBFileMgr* mgr = &lbl_803D6DE0;
    if (mgr->handlers) MemFree(mgr->handlers);
    memset(mgr, 0, sizeof(DBFileMgr));
}

// Sets flags of the loader (DBFileMgrFlags).
void DBFileMgr__SetFlags(unsigned mask) { lbl_803D6DE0.flags |= mask; }

void DBFileMgr__ClearFlags(unsigned mask) { lbl_803D6DE0.flags &= ~mask; }

int DBFileMgr__TestFlags(unsigned mask) {
    int set = 1;
    if (!(lbl_803D6DE0.flags & mask)) set = 0;
    return set;
}

// Saves the flags of the loader. Three levels at most, which is not checked.
void DBFileMgr__PushFlags() { lbl_803D6DE0.flagStack[lbl_803D6DE0.flagDepth++] = lbl_803D6DE0.flags; }

void DBFileMgr__PopFlags() {
    lbl_803D6DE0.flagDepth--;
    lbl_803D6DE0.flags = lbl_803D6DE0.flagStack[lbl_803D6DE0.flagDepth];
}

// Name of a chunk, 0 when it has none.
char* Database__GetObjectName(DatabaseChunk* chunk) {
    if ((chunk->flags & kChunkNamed) && chunk->name[0]) return chunk->name;
    return 0;
}

// Loads a database. One that is loaded already is returned; its texture set goes to the front of the list of sets and its
// chunk 0x67 becomes the current one.
// Returns 0 when the file is missing. filter: may be 0, returns 0 for a chunk to skip. outFirst: data of the first chunk.
DatabaseFile* dblLoad(const char* name, DatabaseChunkFilter filter, GP(char)* outFirst) {
    lbl_803D6DE0.error = 0;
    DatabaseFile* file = dblFind(name);
    if (file) {
        char* section = dblFindSection(kChunkTextures, "1000", file, 0);
        if (section || (section = dblFindSection(kChunkTextures86, "1000", file, 0)) != 0) TextureMgr__MakeSetCurrent((TextureSet*)section);
        section = dblFindSection(0x67, "1000", file, 0);
        if (section) TextureMgr__SetMaterialTable((DatabaseTable*)section);
        return file;
    }
    if (!Database__LoadFileBuffer(name)) {
        CmdCon__PrintNotify(gConsole, " >>>>>>>> dblLoad: unable to load file: %s\n", File__GetGcnDataPath((int)name));
        Database__FinishLoadBuffer(1, 0);
        return 0;
    }
    CmdCon__Print(gConsole, "Loading file: %s\n", File__GetGcnDataPath((int)name));
    Profiler__Start(PROFILE_DBL_PARSE);
    file = Database__ParseFile(name, 0, filter, outFirst);
    Profiler__Stop(PROFILE_DBL_PARSE);
    return file;
}

// Loads a database that is in memory already. keepBuffer: the caller goes on owning the memory.
DatabaseFile* Database__LoadFromMemory(const char* name, char* data, int size, int keepBuffer, DatabaseChunkFilter filter,
                                       GP(char)* outFirst) {
    Database__SetFileBuffer(data, size);
    Profiler__Start(PROFILE_DBL_PARSE);
    DatabaseFile* file = Database__ParseFile(name, keepBuffer, filter, outFirst);
    Profiler__Stop(PROFILE_DBL_PARSE);
    return file;
}

// Loads a database from memory in a task of its own, then calls callback(owner, file).
int Database__LoadFromMemoryAsync(const char* name, char* data, int size, int keepBuffer, int owner,
                                  void (*callback)(int, DatabaseFile*)) {
    Task* task = (Task*)Task__Create((int)&Database__AsyncLoadTask, 0, 0x10AD10AD, 0xFF, 0x1000, 0x400, 1);
    AsyncLoad* load = (AsyncLoad*)task->buf;
    strcpy(load->name, name);
    load->data = data;
    load->size = size;
    load->keepBuffer = keepBuffer;
    load->owner = owner;
    load->callback = callback;
    return 1;
}

void Database__AsyncLoadTask() {
    AsyncLoad* load = (AsyncLoad*)lbl_80405F20->buf;
    DBFileMgr__PushFlags();
    DBFileMgr__SetFlags(kDbFileYield);
    DBFileMgr__ClearFlags(kDbFileCompact);
    Database__SetFileBuffer(load->data, load->size);
    DatabaseFile* file = Database__ParseFile(load->name, load->keepBuffer, 0, 0);
    DBFileMgr__PopFlags();
    load->callback(load->owner, file);
    Task__Exit();
}

// Loaded file whose path ends with name, 0 if there is none.
DatabaseFile* dblFind(const char* name) {
    for (DatabaseFile* file = Database__FirstObject(kObjectDatabaseFile); file; file = Database__NextObject()) {
        if (Database__PathSuffixMatches(name, file->name)) return file;
    }
    return 0;
}

// Name of the loaded file that has the record with this id. outType: type of the record, may be 0.
char* Database__GetFileNameForObject(int id, U16* outType) {
    for (DatabaseFile* file = Database__FirstObject(kObjectDatabaseFile); file; file = Database__NextObject()) {
        if (Database__FindObjectByType(file, kRecordAny, 0, id, outType, 0, 0, 0)) return file->name;
    }
    return 0;
}

// Id of the first record of a loaded file, 0 if the file is not loaded. outType: type of the record, may be 0.
int Database__GetFirstRecordId(const char* name, U16* outType) {
    S32 id;
    DatabaseFile* file = Database__FirstObject(kObjectDatabaseFile);
    while (file && Database__ComparePaths(file->name, name)) file = Database__NextObject();
    if (file) {
        Database__FindObjectByType(file, kRecordAny, 0, 0, outType, 0, 0, &id);
        return id;
    }
    return 0;
}

// Whether path (at most 0x100 characters) ends with name. Case is ignored, and a / in name fits a \ in path.
int Database__PathSuffixMatches(const char* name, const char* path) {
    char suffix[0x100];
    strncpy(suffix, name, sizeof(suffix));
    char* p = suffix;
    if (*p) {
        int left = sizeof(suffix);
        do {
            if (*p == '/') *p = '\\';
            if (!*++p) break;
        } while (--left);
    }
    unsigned length = strlen(suffix);
    unsigned pathLength;
    if (!path[0xFF]) pathLength = strlen(path);
    else pathLength = 0x100;
    if (length > pathLength) return 0;
    return strncasecmp(suffix, path + (pathLength - length), length) == 0;
}

// The chunk is used where it is, in the file buffer.
static inline void KeepInPlace(char* data, GP(char)* out, S32* size) {
    *out = data;
    *size = lbl_803D6DE0.chunk.size;
    lbl_803D6DE0.chunk.flags &= ~kChunkDiscard;
}

// Loads the file in the buffer: gives each chunk to the loader of its type and registers the result as a record of the
// file. Returns 0 when it is not a database.
// keepBuffer: the caller goes on owning the buffer. filter: may be 0, returns 0 for a chunk to skip.
DatabaseFile* Database__ParseFile(const char* name, int keepBuffer, DatabaseChunkFilter filter, GP(char)* outFirst) {
    DatabaseFile* file = Database__CreateHandle(name, lbl_803D6DE0.data);
    lbl_803D6DE0.firstFile = file;
    lbl_803D6DE0.currentFile = file;
    Database__RegisterObject(file, kObjectDatabaseFile);
    lbl_80406070 = 0;
    if (!Database__ReadFileHeader()) {
        Database__FinishLoadBuffer(1, keepBuffer);
        return 0;
    }
    int chunksLeft = lbl_803D6DE0.header.chunkCount;
    lbl_804057E0 = 1;
    char* first = 0;
    while (chunksLeft--) {
        GP(char) data;
        GP(char) out;
        S32 size;
        LoadIdleCallback();
        Database__ReadObjectHeader(&data);
        out = 0;
        size = 0;
        if (filter && !filter(&lbl_803D6DE0.chunk)) {
            lbl_803D6DE0.chunk.type = kChunkSkipped;
            lbl_803D6DE0.chunk.flags |= kChunkDiscard;
        }
        switch (lbl_803D6DE0.chunk.type) {
        case kChunkModel20: case kChunkModel21: case kChunkModel27:
            Database__LoadModel((Model*)data, &lbl_803D6DE0.chunk, (GP(void)*)&out, &size);
            break;
        case kChunkModels22: case kChunkModels23: case kChunkModels28:
            Database__LoadModelTable((DatabaseTable*)data, &lbl_803D6DE0.chunk, (GP(void)*)&out, &size);
            break;
        case kChunkLodSets:
            Database__LoadChunk98(data, &lbl_803D6DE0.chunk, &out, &size);
            break;
        case kChunkInstances:
            Database__LoadChunk96((DatabaseTable*)data, &lbl_803D6DE0.chunk, (DatabaseTable**)&out, &size);
            break;
        case 0x61:
            Database__LoadChunk97(data, &lbl_803D6DE0.chunk, &out, &size);
            break;
        case kChunkPaths:
            Database__LoadPaths(data, &lbl_803D6DE0.chunk, &out, &size);
            break;
        case 0x210:
            Database__LoadChunk528(data, &lbl_803D6DE0.chunk, &out, &size);
            break;
        case kChunkNamedPoints:
            Database__LoadNamedPoints(data, &lbl_803D6DE0.chunk, &out, &size);
            break;
        case 0x600:
            Database__LoadEnvSounds(data, &lbl_803D6DE0.chunk, &out, &size);
            break;
        case 0x601:
            Database__LoadEnvZones(data, &lbl_803D6DE0.chunk, &out, &size);
            break;
        case 0x608:
            Database__LoadLightGlows(data, &lbl_803D6DE0.chunk, &out, &size);
            break;
        case 0x610:
            Database__LoadWaterSurfaces(data, &lbl_803D6DE0.chunk, &out, &size);
            break;
        case 0x63:
            Database__LoadChunk99(data, &lbl_803D6DE0.chunk, &out, &size);
            break;
        case kChunkParticleDefs:
            Database__LoadChunk102(data, &lbl_803D6DE0.chunk, &out, &size);
            break;
        case 0x65:
            ParticleLibrary__LoadParticleDefs(data, &lbl_803D6DE0.chunk, &out, &size);
            break;
        case 0x64:
            ParticleLibrary__LoadEmitterDefs(data, &lbl_803D6DE0.chunk, &out, &size);
            break;
        case 0x6A:
            ParticleLibrary__LoadSwooshDefs(data, &lbl_803D6DE0.chunk, &out, &size);
            break;
        case 0x6C:
            ParticleLibrary__LoadSwooshGeneratorDefs(data, &lbl_803D6DE0.chunk, &out, &size);
            break;
        case kChunkTextures: case kChunkTextures86:
            TextureMgr__LoadTextureSet(name, (TextureSetFile*)data, &lbl_803D6DE0.chunk, (TextureSet**)&out, &size);
            break;
        case 0x87:
            TextureMgr__RegisterTextureSet((TextureAnimFile*)data, &lbl_803D6DE0.chunk, (TextureAnimFile**)&out, &size);
            break;
        case kChunkAnimations:
            AnimationTable__LoadChunk((AnimationTable*)data, &lbl_803D6DE0.chunk, (GP(AnimationTable)*)&out, &size);
            break;
        case 0x101:
            Database__LoadChunk257((BoneMirrorTable*)data, &lbl_803D6DE0.chunk, (GP(void)*)&out, &size);
            break;
        case 0x103:
            Database__LoadChunk259((U32*)data, &lbl_803D6DE0.chunk, (GP(void)*)&out, &size);
            break;
        case 0x25: case 0x26:
            Database__LoadScript(data, &lbl_803D6DE0.chunk, &out, &size);
            break;
        case 0x67:
            Database__LoadChunk103((DatabaseTable*)data, &lbl_803D6DE0.chunk, (DatabaseTable**)&out, &size);
            break;
        case 0x206:
            Database__LoadChunk518(data, &lbl_803D6DE0.chunk, &out, &size);
            break;
        case 0x207:
            Database__LoadChunk519(data, &lbl_803D6DE0.chunk, &out, &size);
            break;
        case 0x208:
            Database__LoadChunk520(data, &lbl_803D6DE0.chunk, &out, &size);
            break;
        case 0x205:
            Database__LoadChunk517(data, &lbl_803D6DE0.chunk, &out, &size);
            break;
        case 0x83: case 0x84: case 0x85: case 0x88: case 0x89: case 0x8A: case 0x8B:
            Database__LoadPointerTableChunk(data, &lbl_803D6DE0.chunk, &out, &size);
            break;
        case 0x90:
            Database__LoadLevelEmitters(data, &lbl_803D6DE0.chunk, &out, &size);
            break;
        case 0x91:
            Database__LoadChunk145(data, &lbl_803D6DE0.chunk, &out, &size);
            break;
        case kChunkSceneTree:
            SceneTree__LoadChunk(data, &lbl_803D6DE0.chunk, &out, &size);
            break;
        case kChunkPartitionVolumes:
            PartitionVolume__LoadChunk(data, &lbl_803D6DE0.chunk, &out, &size);
            break;
        case 0x200:
            SceneLights__LoadChunk(data, &lbl_803D6DE0.chunk, &out, &size);
            break;
        case 0x202:
            lbl_803D6DE0.chunk.flags |= kChunkDiscard;
            break;
        case 0x209:                 // text: texture animations of the instances
            Database__LoadChunk521(data, &lbl_803D6DE0.chunk, &out, &size);
            lbl_803D6DE0.chunk.flags |= kChunkDiscard;
            break;
        case 0x280: case 0x281: case 0x282: case 0x283:
            KeepInPlace(data, &out, &size);
            break;
        case 0x403:
            KeepInPlace(data, &out, &size);
            break;
        case 0x402: case 0x404: case kChunkFile: {
            // Copied to the heap in virtual memory, if there is room.
            int enabled = OSDisableInterrupts();
            OSDisableScheduler();
            OSRestoreInterrupts(enabled);
            int pool = MemPool__SetCurrent(gVirtualPool[0]);
            char* copy = (char*)MemAlloc(lbl_803D6DE0.chunk.size, 8);
            MemPool__SetCurrent(pool);
            enabled = OSDisableInterrupts();
            OSEnableScheduler();
            OSRestoreInterrupts(enabled);
            if (!copy) {
                KeepInPlace(data, &out, &size);
            } else {
                CopyBytes(copy, data, lbl_803D6DE0.chunk.size);
                lbl_803D6DE0.chunk.flags |= kChunkDiscard;
                out = copy;
                size = lbl_803D6DE0.chunk.size;
            }
            break;
        }
        case kChunkKeyCurves: {
            // These are little-endian in all files.
            Database__SwapAndFixupPointerArray(data);
            DatabaseTable* table = (DatabaseTable*)data;
            for (int i = 0; i < table->count; i++) {
                KeyCurve* curve = (KeyCurve*)dblGetItem(table, i);
                Swap(curve->lastKey);
                Swap(curve->startTime);
                Swap(curve->endTime);
                // Pairs of time and value, three for each key but the last.
                F32* v = &curve->keys[0].time;
                for (int j = 0; j < curve->lastKey * 3 + 1; j++) {
                    Swap(v[0]);
                    Swap(v[1]);
                    v += 2;
                }
            }
            KeepInPlace(data, &out, &size);
            break;
        }
        case kChunkXml:
            out = XmlParse(data, lbl_803D6DE0.chunk.size, 1);
            lbl_803D6DE0.chunk.flags |= kChunkDiscard;
            break;
        case kChunkDatabase:
            file = Database__CreateHandle(data, 0);
            lbl_803D6DE0.currentFile = file;
            Database__RegisterObject(file, kObjectDatabaseFile);
            if (lbl_803D6DE0.flags & kDbFileKeepAlignment) lbl_803D6DE0.chunk.flags &= ~kChunkDiscard;
            break;
        case 0x302:
            Audio__LoadBankFromImage(gSound, (SoundBankFile*)data, &lbl_803D6DE0.chunk, (SoundBank**)&out, &size);
            break;
        case 0x6B: case 0x300: case 0x301: case kChunkSkipped:
            break;
        default:
            for (int i = 0; i < lbl_803D6DE0.handlerCount; i++) {
                if (lbl_803D6DE0.handlers[i].type == lbl_803D6DE0.chunk.type) {
                    lbl_803D6DE0.handlers[i].load(data, &lbl_803D6DE0.chunk, &out, &size);
                    break;
                }
            }
            break;
        }
        if (out) {
            Database__RegisterRecord(file, kObjectDatabaseFile, out, lbl_803D6DE0.chunk.type, 0,
                                     Database__GetObjectName(&lbl_803D6DE0.chunk), size);
            if (!first) first = out;
        }
        Database__FinishChunk(out);
        if (lbl_803D6DE0.afterChunk) {
            lbl_803D6DE0.afterChunk();
            lbl_803D6DE0.afterChunk = 0;
        }
        if (lbl_803D6DE0.flags & kDbFileYield) Task__SleepSteps(1);
    }
    PPCSync();
    lbl_804057E0 = 0;
    lbl_803D6DE0.currentFile = 0;
    int discard = 0;
    if ((lbl_803D6DE0.header.flags & 1) || lbl_803D6DE0.cur == lbl_803D6DE0.data) discard = 1;
    file = lbl_803D6DE0.firstFile;
    file->dataSize = lbl_803D6DE0.cur - file->data;
    if (discard || keepBuffer) {
        file->data = 0;
        file->dataSize = 0;
    }
    if (!Database__FinishLoadBuffer(discard, keepBuffer)) return 0;
    if (outFirst) *outFirst = first;
    return file;
}

// New DatabaseFile. name: stored with \ for each /. data: the file buffer, or 0.
DatabaseFile* Database__CreateHandle(const char* name, char* data) {
    DatabaseFile* file = (DatabaseFile*)MemAlloc(sizeof(DatabaseFile), 8);
    file->dataSize = 0;
    file->data = data;
    if (data) file->unk_00C = lbl_803D6DE0.available;
    else file->unk_00C = 0;
    file->persistent = 0;
    file->unk_010_1 = 0;
    file->unk_010_2 = 0;
    strncpy(file->name, name, sizeof(file->name));
    file->name[sizeof(file->name) - 1] = 0;
    for (char* s = strchr(file->name, '/'); s; s = strchr(s, '/')) *s = '\\';
    file->windGroup = WindMgr__AllocateGroupId();
    file->particleGroup = ParticleMgr__AllocateGroupId();
    return file;
}

// Unloads a file. Returns 0 when the file is persistent and force is 0.
int Database__UnloadFile(DatabaseFile* file, int force) {
    if (!file) return 1;
    if (file->persistent && !force) return 0;
    ParticleMgr__KillGroupEmitters(file->particleGroup, 0);
    WindMgr__FreeGroup(file->windGroup);
    U16 type;
    for (char* data = Database__FindObjectByType(file, kRecordAny, 0, 0, &type, 0, 0, 0); data; data = Database__NextRecord())
        Database__FreeChunkData(data, type);
    if (file->data) {
        MemFree(file->data);
        file->data = 0;
    }
    Database__UnloadType(file);
    MemFree(file);
    return 1;
}

// Releases what the loader of a chunk made, and the chunk itself if it is not in the file buffer. type: ChunkType
void Database__FreeChunkData(void* data, U16 type) {
    int i;
    DatabaseTable* table = (DatabaseTable*)data;
    void* block = 0;
    switch (type) {
    case kChunkInstances:
        for (i = 0; i < table->count; i++) RenderInstance__ReleaseRuntimeData((Instance*)dblGetItem(table, i));
        break;
    case kChunkTextures:
    case kChunkTextures86:
        TextureMgr__UnloadTextureSet((TextureSet*)data);
        break;
    case 0x87:
        fn_802B80C4((TextureAnimFile*)data);
        break;
    case kChunkModel20:
    case kChunkModel21:
    case kChunkModel27:
        Database__FreeObjectData((char*)data);
        Database__UnloadType(data);
        break;
    case kChunkModels22:
    case kChunkModels23:
    case kChunkModels28:
        for (i = 0; i < table->count; i++) {
            void* model = dblGetItem(table, i);
            Database__FreeObjectData((char*)model);
            Database__UnloadType(model);
        }
        break;
    case 0x25:
    case 0x26:
    case kChunkAnimations:
        Database__UnloadType(data);
        block = data;
        break;
    case kChunkPartitionVolumes:
        for (i = 0; i < table->count; i++) {
            PartitionVolume* volume = (PartitionVolume*)dblGetItem(table, i);
            if (OFF(ObbShape*, volume, 0x38)) {
                Heap_Delete(OFF(ObbShape*, volume, 0x38));
                OFF(ObbShape*, volume, 0x38) = 0;
            }
        }
        break;
    case kChunkXml:
        XmlFree(data);
        break;
    case 0x402:
    case 0x404:
    case kChunkFile:
        block = data;
        break;
    case 0x64: case 0x65: case kChunkParticleDefs: case 0x67: case kChunkSceneTree:
    case 0x6A:
    case 0x6C:
    case 0x83: case 0x84: case 0x85:
    case 0x88:
    case 0x8A: case 0x8B:
    case 0x90:
    case kChunkKeyCurves:
    case 0x103:
    case 0x200:
    case 0x202:
    case 0x205:
    case 0x210:
    case 0x280: case 0x281: case 0x282: case 0x283:
    case 0x300: case 0x301:
    case 0x600: case 0x601:
    case 0x608:
        break;
    }
    if (block) MemFree(block);
}

// Data of the first chunk of a file with this type and name (0: any name).
char* dblFindSection(int type, const char* name, DatabaseFile* file, S32* outSize) {
    return Database__FindObjectByType(file, type, name, 0, 0, 0, outSize, 0);
}

// The same in the file that is being loaded, for references between its chunks.
char* Database__FindInCurrentFile(int type, const char* name, S32* outSize) {
    return Database__FindObjectByType(lbl_803D6DE0.currentFile, type, name, 0, 0, 0, outSize, 0);
}

// The same in all loaded files.
char* Database__FindObjectInLoadedFiles(int type, const char* name, S32* outSize) {
    for (DatabaseFile* file = Database__FirstObject(kObjectDatabaseFile); file; file = Database__NextObject()) {
        char* data = Database__FindObjectByType(file, type, name, 0, 0, 0, outSize, 0);
        if (data) return data;
    }
    return 0;
}

int Database__GetWindGroup(DatabaseFile* file) { return file ? file->windGroup : 0; }

unsigned Database__GetParticleGroup(DatabaseFile* file) {
    if (!file) return 0;
    return file->particleGroup;
}

// The object that a file is for: its first set of levels of detail, else its model, else the first of its models.
void Database__ResolveRootObject(ModelRef* out, DatabaseFile* file, const char* name) {
    DatabaseTable* table = (DatabaseTable*)dblFindSection(kChunkLodSets, name, file, 0);
    if (table) {
        out->lods = (LodSet*)dblGetItem(table, 0);
        out->model = 0;
        return;
    }
    out->model = (Model*)dblFindSection(kChunkModel21, name, file, 0);
    if (!out->model) {
        out->model = (Model*)dblFindSection(kChunkModel20, name, file, 0);
        if (!out->model) {
            out->model = (Model*)dblFindSection(kChunkModel27, name, file, 0);
            if (!out->model) {
                table = (DatabaseTable*)dblFindSection(kChunkModels22, name, file, 0);
                if (!table) table = (DatabaseTable*)dblFindSection(kChunkModels23, name, file, 0);
                if (!table) table = (DatabaseTable*)dblFindSection(kChunkModels28, name, file, 0);
                if (table) out->model = (Model*)dblGetItem(table, 0);
            }
        }
    }
    out->lods = 0;
}

// Loaded file whose object "1000" is the one of ref. Models from a table of models are not found.
DatabaseFile* Database__FindFileContainingObject(ModelRef* ref) {
    for (DatabaseFile* file = Database__FirstObject(kObjectDatabaseFile); file; file = Database__NextObject()) {
        if (ref->lods) {
            void* table = dblFindSection(kChunkLodSets, "1000", file, 0);
            if (table && ref->lods == dblGetItem(table, 0)) return file;
        } else if (ref->model == (Model*)dblFindSection(kChunkModel21, "1000", file, 0) ||
                   ref->model == (Model*)dblFindSection(kChunkModel20, "1000", file, 0) ||
                   ref->model == (Model*)dblFindSection(kChunkModel27, "1000", file, 0)) {
            return file;
        }
    }
    return 0;
}

void fn_802752B8(int on) { lbl_803D6DE0.unk_0A0 = on; }

// Keeps a file loaded until it is unloaded with force. Its textures become persistent whatever on is.
void Database__SetPersistent(DatabaseFile* file, int on) {
    if (!file) return;
    file->persistent = on;
    U16 type;
    for (char* data = Database__FindObjectByType(file, kRecordAny, 0, 0, &type, 0, 0, 0); data; data = Database__NextRecord()) {
        if (type == kChunkTextures || type == kChunkTextures86) TextureSet__SetPersistent((TextureSet*)data);
    }
}

void fn_8027534C(DatabaseFile* file) {
    if (file) file->unk_010_1 = 1;
}

// Reads a file into the buffer of the loader, from the registered compressed files if it is there. Returns 0 on failure.
int Database__LoadFileBuffer(const char* name) {
    DBFileMgr* mgr = &lbl_803D6DE0;
    int size;
    mgr->data = 0;
    MemHeap__SetAllocFromFront(1);
    char* packed = (char*)CompressedBlock__FindRegistered(name);
    if (packed) {
        size = Compress__GetUnpackedSize(packed);
        mgr->data = (char*)MemAlloc(size, 0x20);
        MemHeap__SetAllocFromFront(0);
        Compress__UnpackBlock(packed, mgr->data);
        mgr->error = 0;
    } else {
        mgr->data = File__LoadToBuffer((int)name, &size, 0);
    }
    MemHeap__SetAllocFromFront(0);
    if (!size) {
        lbl_803D6DE0.error = 2;
        return 0;
    }
    DBFileMgr* loaded = &lbl_803D6DE0;
    if (!loaded->data) {
        loaded->error = 1;
        return 0;
    }
    loaded->cur = loaded->data;
    loaded->available = size;
    return 1;
}

// Gives the loader a file that is in memory.
int Database__SetFileBuffer(char* data, int size) {
    lbl_803D6DE0.data = data;
    lbl_803D6DE0.cur = data;
    lbl_803D6DE0.available = size;
    return 1;
}

// Reads the header of the file in the buffer and finds its byte order; 0 when it is not a database.
int Database__ReadFileHeader() {
    lbl_803D6DE0.header = *(DatabaseHeader*)lbl_803D6DE0.cur;
    int prefix = atoi(lbl_803D6DE0.header.prefixSize);
    if (prefix) CopyBytes(&lbl_803D6DE0.header, lbl_803D6DE0.cur + prefix, sizeof(DatabaseHeader));
    if (!(lbl_803D6DE0.flags & kDbFileKeepAlignment)) {
        Database__DiscardBufferBytes(prefix + sizeof(DatabaseHeader));
    } else {
        int used = prefix + sizeof(DatabaseHeader);
        if (used & 0x1F) Database__DiscardBufferBytes(used);
        else Database__SkipBufferBytes(used);
    }
    if (strcmp(lbl_803D6DE0.header.magic, "DB") && strcmp(lbl_803D6DE0.header.magic, "GCN")) {
        lbl_803D6DE0.error = 3;
        return 0;
    }
    DBFileMgr* mgr = &lbl_803D6DE0;
    if (mgr->header.version != kDatabaseVersion) {
        mgr->header.version = Swapped(mgr->header.version);
        mgr->header.flags = Swapped(mgr->header.flags);
        mgr->header.chunkCount = Swapped(mgr->header.chunkCount);
        mgr->header.unk_01C = Swapped(mgr->header.unk_01C);
        if (mgr->header.version != kDatabaseVersion) {
            mgr->error = 3;
            return 0;
        }
        lbl_80406070 = 1;
    }
    return 1;
}
}
