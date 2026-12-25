// Loader of the .dbl databases: loading and unloading of files, the chunk types, and searches in the loaded files.
#include "game/functions.h"
#include "game/byte_order.h"
#include "game/files.h"
#include "game/gfx.h"
#include "game/heap.h"
#include "game/list.h"
#include "game/tasks.h"
#include "game/model.h"
#include "game/path.h"
#include "game/sound.h"
#include "game/variables.h"

// Arguments of Database__AsyncLoadTask, at the start of its stack.
struct AsyncLoad {
    char name[0x100];
    GP(char) data;                  // 0x100
    S32 size;                       // 0x104
    GP(void) owner;                 // 0x108, given back to the callback
    S32 keepBuffer;                 // 0x10C
    GFN(void, callback, (void* owner, DatabaseFile* file));   // 0x110
};
OFFSET_CHECK(AsyncLoad, callback, 0x110);

enum { kDatabaseVersion = 0x100 };

extern "C" {
DBFileMgr gDBFileMgr;
S32 gSwapDatabase;
S32 gLoadingDatabase = 0;                           // 1 while a file is loaded, never read
}

// The registered database files, one after the other.
static inline DatabaseFile* FirstFile() { return (DatabaseFile*)Database__FirstObject(kObjectDatabaseFile); }
static inline DatabaseFile* NextFile() { return (DatabaseFile*)Database__NextObject(); }

extern "C" {
// handlerCount: loaders of extra chunk types
void DBFileMgr__Initialize(int handlerCount) {
    int count = handlerCount;
    memset(&gDBFileMgr, 0, sizeof(DBFileMgr));
    gDBFileMgr.flags = kDbFileCompact;
    gDBFileMgr.error = 0;
    gDBFileMgr.data = 0;
    gDBFileMgr.unk_020 = 0;
    gDBFileMgr.unk_028 = 0;
    gDBFileMgr.firstFile = 0;
    gDBFileMgr.currentFile = 0;
    gDBFileMgr.afterChunk = 0;
    gDBFileMgr.levelLoading = 1;
    gDBFileMgr.handlerCount = count;
    gDBFileMgr.handlers = (DatabaseChunkHandler*)MemAlloc(count * sizeof(DatabaseChunkHandler), 8);
    memset(gDBFileMgr.handlers, 0, gDBFileMgr.handlerCount * sizeof(DatabaseChunkHandler));
}

// force: also the persistent files
void DBFileMgr__UnloadAll(int force) {
    for (DatabaseFile* file = FirstFile(); file; file = NextFile()) Database__UnloadFile(file, force);
    DBFileMgr__ClearFlags(kDbFileLoadedOnly);
    TevMaterialCache__Clear(gGfxContext);
}

// Unloads all files and clears the manager.
void DBFileMgr__Shutdown() {
    DBFileMgr__UnloadAll(1);
    DBFileMgr* mgr = &gDBFileMgr;
    if (mgr->handlers) MemFree(mgr->handlers);
    memset(mgr, 0, sizeof(DBFileMgr));
}

// Sets flags of the loader (DBFileMgrFlags).
void DBFileMgr__SetFlags(unsigned mask) { gDBFileMgr.flags |= mask; }

void DBFileMgr__ClearFlags(unsigned mask) { gDBFileMgr.flags &= ~mask; }

int DBFileMgr__TestFlags(unsigned mask) {
    int set = 1;
    if (!(gDBFileMgr.flags & mask)) set = 0;
    return set;
}

// Saves the flags of the loader. Three levels at most, which is not checked.
void DBFileMgr__PushFlags() { gDBFileMgr.flagStack[gDBFileMgr.flagDepth++] = gDBFileMgr.flags; }

void DBFileMgr__PopFlags() {
    gDBFileMgr.flagDepth--;
    gDBFileMgr.flags = gDBFileMgr.flagStack[gDBFileMgr.flagDepth];
}

// Name of a chunk, 0 when it has none.
char* Database__GetChunkName(DatabaseChunk* chunk) {
    if ((chunk->flags & kChunkNamed) && chunk->name[0]) return chunk->name;
    return 0;
}

// Loads a database. One that is loaded already is returned; its texture set goes to the front of the list of sets and its
// materials (kChunkMaterials) become the current ones.
// Returns 0 when the file is missing. filter: may be 0, returns 0 for a chunk to skip. outFirst: data of the first chunk.
DatabaseFile* dblLoad(const char* name, DatabaseChunkFilter filter, GP(char)* outFirst) {
    gDBFileMgr.error = 0;
    DatabaseFile* file = dblFind(name);
    if (file) {
        char* section = dblFindSection(kChunkTextures, "1000", file, 0);
        if (section || (section = dblFindSection(kChunkTextures86, "1000", file, 0)) != 0) TextureMgr__MakeSetCurrent((TextureSet*)section);
        section = dblFindSection(kChunkMaterials, "1000", file, 0);
        if (section) TextureMgr__SetMaterialTable((DatabaseTable*)section);
        return file;
    }
    if (!Database__LoadFileBuffer(name)) {
        CmdCon__PrintNotify(gConsole, " >>>>>>>> dblLoad: unable to load file: %s\n", File__GetGcnDataPath(name));
        Database__FinishLoadBuffer(1, 0);
        return 0;
    }
    CmdCon__Print(gConsole, "Loading file: %s\n", File__GetGcnDataPath(name));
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
int Database__LoadFromMemoryAsync(const char* name, char* data, int size, int keepBuffer, void* owner,
                                  void (*callback)(void* owner, DatabaseFile* file)) {
    Task* task = Task__Create(Database__AsyncLoadTask, 0, 0x10AD10AD, 0xFF, 0x1000, 0x400, 1);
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
    AsyncLoad* load = (AsyncLoad*)gCurrentTask->buf;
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
    for (DatabaseFile* file = FirstFile(); file; file = NextFile()) {
        if (Database__PathSuffixMatches(name, file->name)) return file;
    }
    return 0;
}

// Name of the loaded file that has the record with this id. outType: type of the record, may be 0.
char* Database__GetFileNameByRecordId(int id, U16* outType) {
    for (DatabaseFile* file = FirstFile(); file; file = NextFile()) {
        if (Database__FindRecord(file, kRecordAny, 0, id, outType, 0, 0, 0)) return file->name;
    }
    return 0;
}

// Id of the first record of a loaded file, the one registered last; 0 if the file is not loaded. outType: type of the record, may be 0.
int Database__GetFirstRecordId(const char* name, U16* outType) {
    S32 id;
    DatabaseFile* file = FirstFile();
    while (file && Database__ComparePaths(file->name, name)) file = NextFile();
    if (file) {
        Database__FindRecord(file, kRecordAny, 0, 0, outType, 0, 0, &id);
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
    *size = gDBFileMgr.chunk.size;
    gDBFileMgr.chunk.flags &= ~kChunkDiscard;
}

// The data of a chunk, or what its loader makes of it.
union ChunkData {
    GP(char) bytes;
    GP(void) any;
    GP(DatabaseTable) table;
    GP(SceneNode) node;
    GP(ts_Script) script;
};

// Loads the file in the buffer: gives each chunk to the loader of its type and registers the result as a record of the
// file. Returns 0 when it is not a database.
// keepBuffer: the caller goes on owning the buffer. filter: may be 0, returns 0 for a chunk to skip.
DatabaseFile* Database__ParseFile(const char* name, int keepBuffer, DatabaseChunkFilter filter, GP(char)* outFirst) {
    DatabaseFile* file = DatabaseFile__Create(name, gDBFileMgr.data);
    gDBFileMgr.firstFile = file;
    gDBFileMgr.currentFile = file;
    Database__RegisterObject(file, kObjectDatabaseFile);
    gSwapDatabase = 0;
    if (!Database__ReadFileHeader()) {
        Database__FinishLoadBuffer(1, keepBuffer);
        return 0;
    }
    int chunksLeft = gDBFileMgr.header.chunkCount;
    gLoadingDatabase = 1;
    char* first = 0;
    while (chunksLeft--) {
        ChunkData data;
        ChunkData out;
        S32 size;
        LoadIdleCallback();
        Database__ReadChunkHeader(&data.bytes);
        out.bytes = 0;
        size = 0;
        if (filter && !filter(&gDBFileMgr.chunk)) {
            gDBFileMgr.chunk.type = kChunkSkipped;
            gDBFileMgr.chunk.flags |= kChunkDiscard;
        }
        switch (gDBFileMgr.chunk.type) {
        case kChunkModel20: case kChunkModel21: case kChunkModel27:
            Database__LoadModel((Model*)data.bytes, &gDBFileMgr.chunk, (GP(void)*)&out.bytes, &size);
            break;
        case kChunkModels22: case kChunkModels23: case kChunkModels28:
            Database__LoadModelTable((DatabaseTable*)data.bytes, &gDBFileMgr.chunk, (GP(void)*)&out.bytes, &size);
            break;
        case kChunkLodSets:
            Database__LoadLodSets(data.table, &gDBFileMgr.chunk, &out.any, &size);
            break;
        case kChunkInstances:
            Database__LoadInstances((DatabaseTable*)data.bytes, &gDBFileMgr.chunk, (DatabaseTable**)&out.bytes, &size);
            break;
        case kChunkInstanceGroups:
            Database__LoadInstanceGroups(data.table, &gDBFileMgr.chunk, &out.any, &size);
            break;
        case kChunkPaths:
            Database__LoadPaths(data.table, &gDBFileMgr.chunk, &out.any, &size);
            break;
        case 0x210:
            Database__LoadChunk528(data.table, &gDBFileMgr.chunk, &out.any, &size);
            break;
        case kChunkNamedPoints:
            Database__LoadNamedPoints(data.table, &gDBFileMgr.chunk, &out.any, &size);
            break;
        case kChunkEnvSounds:
            Database__LoadEnvSounds(data.table, &gDBFileMgr.chunk, &out.any, &size);
            break;
        case kChunkEnvZones:
            Database__LoadEnvZones(data.table, &gDBFileMgr.chunk, &out.any, &size);
            break;
        case kChunkLightGlows:
            Database__LoadLightGlows(data.table, &gDBFileMgr.chunk, &out.any, &size);
            break;
        case kChunkWaterSurfaces:
            Database__LoadWaterSurfaces(data.table, &gDBFileMgr.chunk, &out.any, &size);
            break;
        case 0x63:
            Database__LoadChunk99(data.bytes, &gDBFileMgr.chunk, &out.any, &size);
            break;
        case kChunkEffects:
            ParticleLibrary__LoadEffectDefs(data.table, &gDBFileMgr.chunk, &out.any, &size);
            break;
        case kChunkParticles:
            ParticleLibrary__LoadParticleDefs(data.table, &gDBFileMgr.chunk, &out.any, &size);
            break;
        case kChunkEmitterDefs:
            ParticleLibrary__LoadEmitterDefs(data.table, &gDBFileMgr.chunk, &out.any, &size);
            break;
        case kChunkSwooshes:
            ParticleLibrary__LoadSwooshDefs(data.table, &gDBFileMgr.chunk, &out.any, &size);
            break;
        case kChunkSwooshGenerators:
            ParticleLibrary__LoadSwooshGeneratorDefs(data.table, &gDBFileMgr.chunk, &out.any, &size);
            break;
        case kChunkTextures: case kChunkTextures86:
            TextureMgr__LoadTextureSet(name, (TextureSetFile*)data.bytes, &gDBFileMgr.chunk, (TextureSet**)&out.bytes, &size);
            break;
        case kChunkAnimatedTexture:
            TextureMgr__RegisterAnimFile((TextureAnimFile*)data.bytes, &gDBFileMgr.chunk, (TextureAnimFile**)&out.bytes, &size);
            break;
        case kChunkAnimations:
            AnimationTable__LoadChunk((AnimationTable*)data.bytes, &gDBFileMgr.chunk, (GP(AnimationTable)*)&out.bytes, &size);
            break;
        case kChunkMirrorTable:
            Database__LoadMirrorTable((BoneMirrorTable*)data.bytes, &gDBFileMgr.chunk, (GP(void)*)&out.bytes, &size);
            break;
        case kChunkMirrorGroups:
            Database__LoadMirrorGroups((U32*)data.bytes, &gDBFileMgr.chunk, (GP(void)*)&out.bytes, &size);
            break;
        case kChunkAiScript: case kChunkAnimScript:
            Database__LoadScript(data.script, &gDBFileMgr.chunk, &out.script, &size);
            break;
        case kChunkMaterials:
            Database__LoadMaterials((DatabaseTable*)data.bytes, &gDBFileMgr.chunk, (DatabaseTable**)&out.bytes, &size);
            break;
        case 0x206:
            Database__LoadChunk518(data.table, &gDBFileMgr.chunk, &out.any, &size);
            break;
        case 0x207:
            Database__LoadChunk519(data.table, &gDBFileMgr.chunk, &out.any, &size);
            break;
        case 0x208:
            Database__LoadChunk520(data.table, &gDBFileMgr.chunk, &out.any, &size);
            break;
        case kChunkInstanceItems:
            Database__LoadInstanceItems(data.table, &gDBFileMgr.chunk, &out.any, &size);
            break;
        case kChunkSurfaceTypes: case kChunkEmitterNames: case kChunkEffectNames: case kChunkParticleNames: case 0x89:
        case kChunkSwooshNames: case kChunkSwooshGeneratorNames:
            Database__LoadPointerTableChunk(data.table, &gDBFileMgr.chunk, &out.table, &size);
            break;
        case kChunkLevelEmitters:
            Database__LoadLevelEmitters(data.table, &gDBFileMgr.chunk, &out.any, &size);
            break;
        case 0x91:
            Database__LoadChunk145(data.bytes, &gDBFileMgr.chunk, &out.any, &size);
            break;
        case kChunkSceneTree:
            SceneTree__LoadChunk(data.node, &gDBFileMgr.chunk, &out.any, &size);
            break;
        case kChunkPartitionVolumes:
            PartitionVolume__LoadChunk(data.table, &gDBFileMgr.chunk, &out.table, &size);
            break;
        case kChunkLights:
            SceneLights__LoadChunk(data.table, &gDBFileMgr.chunk, &out.table, &size);
            break;
        case 0x202:
            gDBFileMgr.chunk.flags |= kChunkDiscard;
            break;
        case kChunkTextureAnimations:
            Database__LoadInstanceSettings(data.bytes, &gDBFileMgr.chunk, &out.bytes, &size);
            gDBFileMgr.chunk.flags |= kChunkDiscard;
            break;
        case 0x280: case 0x281: case 0x282: case 0x283:
            KeepInPlace(data.bytes, &out.bytes, &size);
            break;
        case kChunkCutsceneScript:
            KeepInPlace(data.bytes, &out.bytes, &size);
            break;
        case kChunkLevelSettings: case kChunkPackedVariables: case kChunkFile: {
            // Copied to the heap in virtual memory, if there is room.
            int enabled = OSDisableInterrupts();
            OSDisableScheduler();
            OSRestoreInterrupts(enabled);
            MemHeap* previous = MemPool__SetCurrent(gRuntimeInfo.virtualHeap);
            char* copy = (char*)MemAlloc(gDBFileMgr.chunk.size, 8);
            MemPool__SetCurrent(previous);
            enabled = OSDisableInterrupts();
            OSEnableScheduler();
            OSRestoreInterrupts(enabled);
            if (!copy) {
                KeepInPlace(data.bytes, &out.bytes, &size);
            } else {
                CopyBytes(copy, data.bytes, gDBFileMgr.chunk.size);
                gDBFileMgr.chunk.flags |= kChunkDiscard;
                out.bytes = copy;
                size = gDBFileMgr.chunk.size;
            }
            break;
        }
        case kChunkKeyCurves: {
            // These are little-endian in all files.
            Database__SwapAndFixupPointerArray(data.table);
            DatabaseTable* table = data.table;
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
            KeepInPlace(data.bytes, &out.bytes, &size);
            break;
        }
        case kChunkXml:
            out.bytes = XmlParse(data.bytes, gDBFileMgr.chunk.size, 1);
            gDBFileMgr.chunk.flags |= kChunkDiscard;
            break;
        case kChunkDatabase:
            file = DatabaseFile__Create(data.bytes, 0);
            gDBFileMgr.currentFile = file;
            Database__RegisterObject(file, kObjectDatabaseFile);
            if (gDBFileMgr.flags & kDbFileKeepAlignment) gDBFileMgr.chunk.flags &= ~kChunkDiscard;
            break;
        case kChunkSoundBank:
            Audio__LoadBankFromImage(gSound, (SoundBankFile*)data.bytes, &gDBFileMgr.chunk, (SoundBank**)&out.bytes, &size);
            break;
        case 0x6B: case 0x300: case 0x301: case kChunkSkipped:
            break;
        default:
            for (int i = 0; i < gDBFileMgr.handlerCount; i++) {
                if (gDBFileMgr.handlers[i].type == gDBFileMgr.chunk.type) {
                    gDBFileMgr.handlers[i].load(data.bytes, &gDBFileMgr.chunk, &out.bytes, &size);
                    break;
                }
            }
            break;
        }
        if (out.bytes) {
            Database__RegisterRecord(file, kObjectDatabaseFile, out.bytes, gDBFileMgr.chunk.type, 0,
                                     Database__GetChunkName(&gDBFileMgr.chunk), size);
            if (!first) first = out.bytes;
        }
        Database__FinishChunk(out.bytes);
        if (gDBFileMgr.afterChunk) {
            gDBFileMgr.afterChunk();
            gDBFileMgr.afterChunk = 0;
        }
        if (gDBFileMgr.flags & kDbFileYield) Task__SleepSteps(1);
    }
    PPCSync();
    gLoadingDatabase = 0;
    gDBFileMgr.currentFile = 0;
    int discard = 0;
    if ((gDBFileMgr.header.flags & 1) || gDBFileMgr.cur == gDBFileMgr.data) discard = 1;
    file = gDBFileMgr.firstFile;
    file->dataSize = gDBFileMgr.cur - file->data;
    if (discard || keepBuffer) {
        file->data = 0;
        file->dataSize = 0;
    }
    if (!Database__FinishLoadBuffer(discard, keepBuffer)) return 0;
    if (outFirst) *outFirst = first;
    return file;
}

// New DatabaseFile. name: stored with \ for each /. data: the file buffer, or 0.
DatabaseFile* DatabaseFile__Create(const char* name, char* data) {
    DatabaseFile* file = (DatabaseFile*)MemAlloc(sizeof(DatabaseFile), 8);
    file->dataSize = 0;
    file->data = data;
    if (data) file->bufferSize = gDBFileMgr.available;
    else file->bufferSize = 0;
    file->persistent = 0;
    file->isLevelFile = 0;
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
    for (char* data = Database__FindRecord(file, kRecordAny, 0, 0, &type, 0, 0, 0); data; data = Database__NextRecord())
        Database__FreeChunkData(data, type);
    if (file->data) {
        MemFree(file->data);
        file->data = 0;
    }
    Database__UnregisterObject(file);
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
    case kChunkAnimatedTexture:
        TextureMgr__UnloadAnimFile((TextureAnimFile*)data);
        break;
    case kChunkModel20:
    case kChunkModel21:
    case kChunkModel27:
        Model__FreeSkeleton((Model*)data);
        Database__UnregisterObject(data);
        break;
    case kChunkModels22:
    case kChunkModels23:
    case kChunkModels28:
        for (i = 0; i < table->count; i++) {
            Model* model = (Model*)dblGetItem(table, i);
            Model__FreeSkeleton(model);
            Database__UnregisterObject(model);
        }
        break;
    case kChunkAiScript:
    case kChunkAnimScript:
    case kChunkAnimations:
        Database__UnregisterObject(data);
        block = data;
        break;
    case kChunkPartitionVolumes:
        for (i = 0; i < table->count; i++) {
            PartitionVolume* volume = (PartitionVolume*)dblGetItem(table, i);
            if (volume->box) {
                Heap_Delete(volume->box);
                volume->box = 0;
            }
        }
        break;
    case kChunkXml:
        XmlFree(data);
        break;
    case kChunkLevelSettings:
    case kChunkPackedVariables:
    case kChunkFile:
        block = data;
        break;
    case kChunkEmitterDefs: case kChunkParticles: case kChunkEffects: case kChunkMaterials: case kChunkSceneTree:
    case kChunkSwooshes:
    case kChunkSwooshGenerators:
    case kChunkSurfaceTypes: case kChunkEmitterNames: case kChunkEffectNames:
    case kChunkParticleNames:
    case kChunkSwooshNames: case kChunkSwooshGeneratorNames:
    case kChunkLevelEmitters:
    case kChunkKeyCurves:
    case kChunkMirrorGroups:
    case kChunkLights:
    case 0x202:
    case kChunkInstanceItems:
    case 0x210:
    case 0x280: case 0x281: case 0x282: case 0x283:
    case 0x300: case 0x301:
    case kChunkEnvSounds: case kChunkEnvZones:
    case kChunkLightGlows:
        break;
    }
    if (block) MemFree(block);
}

// Data of the chunk of a file with this type and name (0: any name), the last one if there are several.
char* dblFindSection(int type, const char* name, DatabaseFile* file, S32* outSize) {
    return Database__FindRecord(file, type, name, 0, 0, 0, outSize, 0);
}

// The same in the file that is being loaded, for references between its chunks.
char* Database__FindInCurrentFile(int type, const char* name, S32* outSize) {
    return Database__FindRecord(gDBFileMgr.currentFile, type, name, 0, 0, 0, outSize, 0);
}

// The same in all loaded files.
char* Database__FindObjectInLoadedFiles(int type, const char* name, S32* outSize) {
    for (DatabaseFile* file = FirstFile(); file; file = NextFile()) {
        char* data = Database__FindRecord(file, type, name, 0, 0, 0, outSize, 0);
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
    for (DatabaseFile* file = FirstFile(); file; file = NextFile()) {
        if (ref->lods) {
            DatabaseTable* table = (DatabaseTable*)dblFindSection(kChunkLodSets, "1000", file, 0);
            if (table && ref->lods == dblGetItem(table, 0)) return file;
        } else if (ref->model == (Model*)dblFindSection(kChunkModel21, "1000", file, 0) ||
                   ref->model == (Model*)dblFindSection(kChunkModel20, "1000", file, 0) ||
                   ref->model == (Model*)dblFindSection(kChunkModel27, "1000", file, 0)) {
            return file;
        }
    }
    return 0;
}

// The callers set gLevelLoading to the same value.
void DBFileMgr__SetLevelLoading(int on) { gDBFileMgr.levelLoading = on; }

// Keeps a file loaded until it is unloaded with force. Its textures become persistent whatever on is.
void Database__SetPersistent(DatabaseFile* file, int on) {
    if (!file) return;
    file->persistent = on;
    U16 type;
    for (char* data = Database__FindRecord(file, kRecordAny, 0, 0, &type, 0, 0, 0); data; data = Database__NextRecord()) {
        if (type == kChunkTextures || type == kChunkTextures86) TextureSet__SetPersistent((TextureSet*)data);
    }
}

void Database__MarkLevelFile(DatabaseFile* file) {
    if (file) file->isLevelFile = 1;
}

// Reads a file into the buffer of the loader, from the registered compressed files if it is there. Returns 0 on failure.
int Database__LoadFileBuffer(const char* name) {
    DBFileMgr* mgr = &gDBFileMgr;
    int size;
    mgr->data = 0;
    MemHeap__SetAllocFromFront(1);
    CompressedBlock* packed = CompressedBlock__FindRegistered(name);
    if (packed) {
        size = Compress__GetUnpackedSize(packed);
        mgr->data = (char*)MemAlloc(size, 0x20);
        MemHeap__SetAllocFromFront(0);
        Compress__UnpackBlock(packed, mgr->data);
        mgr->error = 0;
    } else {
        mgr->data = File__LoadToBuffer(name, &size, 0);
    }
    MemHeap__SetAllocFromFront(0);
    if (!size) {
        gDBFileMgr.error = 2;
        return 0;
    }
    DBFileMgr* loaded = &gDBFileMgr;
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
    gDBFileMgr.data = data;
    gDBFileMgr.cur = data;
    gDBFileMgr.available = size;
    return 1;
}

// Reads the header of the file in the buffer and finds its byte order; 0 when it is not a database.
int Database__ReadFileHeader() {
    gDBFileMgr.header = *(DatabaseHeader*)gDBFileMgr.cur;
    int prefix = atoi(gDBFileMgr.header.prefixSize);
    if (prefix) CopyBytes(&gDBFileMgr.header, gDBFileMgr.cur + prefix, sizeof(DatabaseHeader));
    if (!(gDBFileMgr.flags & kDbFileKeepAlignment)) {
        Database__DiscardBufferBytes(prefix + sizeof(DatabaseHeader));
    } else {
        int used = prefix + sizeof(DatabaseHeader);
        if (used & 0x1F) Database__DiscardBufferBytes(used);
        else Database__SkipBufferBytes(used);
    }
    if (strcmp(gDBFileMgr.header.magic, "DB") && strcmp(gDBFileMgr.header.magic, "GCN")) {
        gDBFileMgr.error = 3;
        return 0;
    }
    DBFileMgr* mgr = &gDBFileMgr;
    if (mgr->header.version != kDatabaseVersion) {
        mgr->header.version = Swapped(mgr->header.version);
        mgr->header.flags = Swapped(mgr->header.flags);
        mgr->header.chunkCount = Swapped(mgr->header.chunkCount);
        mgr->header.unk_01C = Swapped(mgr->header.unk_01C);
        if (mgr->header.version != kDatabaseVersion) {
            mgr->error = 3;
            return 0;
        }
        gSwapDatabase = 1;
    }
    return 1;
}
}
