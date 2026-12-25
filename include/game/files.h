#ifndef GAME_FILES_H
#define GAME_FILES_H
// The file layer, from the bottom up: DvdFile (one file on the disc), Archive and FileStream (files packed in archives),
// FileHandle (either of the two), File (whole file in memory, or a buffered writer), then the .dbl databases and the
// LoadContext that finds a level's data in them. The type names are descriptive.
#include "port/types.h"
#include "math/geom.h"
#include "game/check.h"
#include "game/list.h"
#include "game/pool.h"

struct FileStream;
struct FileHandle;
struct ObbShape;
struct SceneNode;

// Values of gFileError
enum FileError {
    kFileOk = 0,
    kFileNotFound = 1,
    kFileBadOffset = 2,
    kFileReadFailed = 3,
    kFileNoFreeHandle = 4,
    kFileWriteFailed = 9,           // the disc cannot be written
    kFileNothingPending = 0xB,
    kFileBusy = 0xC,
    kFileCoverOpen = 0xD,           // 0xD to 0x11: state of the drive
    kFileNoDisk = 0xE,
    kFileWrongDisk = 0xF,
    kFileRetry = 0x10,
    kFileFatal = 0x11
};

// Flags of the open functions
enum FileOpenFlags {
    kFileOpenLoose = 1,             // open the file on the disc, not in an archive
    kFileOpenAsync = 2              // reads and seeks return at once
};

// DvdFile::operation
enum DvdOperation {
    kDvdNone = 0,
    kDvdSeek = 1,
    kDvdRead = 2,
    kDvdWrite = 3
};

// DVDCommandBlock and DVDFileInfo of the SDK.
struct DvdCommandBlock {
    char unk_00[0x2C];
    GP(void) userData;              // 0x2C
};
SIZE_CHECK(DvdCommandBlock, 0x30);
struct DvdFileInfo {
    DvdCommandBlock block;
    U32 start;                      // 0x30, place on the disc
    U32 length;                     // 0x34
    GP(void) callback;              // 0x38
};
SIZE_CHECK(DvdFileInfo, 0x3C);

// Open file on the disc.
struct DvdFile {
    S32 flags;                      // 0x00, FileOpenFlags
    S32 pos;                        // 0x04
    S32 size;                       // 0x08
    GP(void) buffer;                // 0x0C, target of the last read
    S32 readSize;                   // 0x10
    S32 busy;                       // 0x14
    S32 operation;                  // 0x18, DvdOperation
    S32 error;                      // 0x1C, FileError
    GP(DvdFile) prev;               // 0x20
    GP(DvdFile) next;               // 0x24
    DvdFileInfo info;               // 0x28, userData points to this file
    S32 alignedSize;                // 0x64, part of readSize read directly into buffer
    S32 restSize;                   // 0x68, rest, read through a 32-byte block
    S32 unk_06C;                    // -1
};
SIZE_CHECK(DvdFile, 0x70);
OFFSET_CHECK(DvdFile, info, 0x28);
OFFSET_CHECK(DvdFile, alignedSize, 0x64);

// File in an Archive.
struct ArchiveEntry {
    GP(char) name;                  // upper case, with backslashes; the entries are sorted by name
    S32 offset;                     // 0x04, address when the archive is in memory
    S32 size;                       // 0x08
};
SIZE_CHECK(ArchiveEntry, 0xC);

// Archive::flags
enum ArchiveFlags {
    kArchiveLoose = 1,              // file is a DvdFile
    kArchiveNested = 2,             // file is a FileStream of another archive
    kArchiveHidden = 0x1000         // searched only when it is named as the owner
};

// Archive::searchOrder and the default gArchiveSearchOrder
enum ArchiveSearch {
    kArchiveLooseFirst = 0,
    kArchiveLooseLast = 1,
    kArchiveOnly = 2,
    kArchiveDefault = 3
};

// One for each archive. Only the code that clears unk_080 is known.
struct ArchiveRecord {
    char unk_000[0x80];
    S32 unk_080;
};
SIZE_CHECK(ArchiveRecord, 0x84);

// Open archive of packed files.
struct Archive {
    U32 flags;                      // 0x00, ArchiveFlags
    S32 searchOrder;                // 0x04, ArchiveSearch
    union {
        GP(void) file;              // 0x08
        GP(DvdFile) dvd;
        GP(FileStream) stream;
    };
    S32 unk_00C;
    S32 entryCount;                 // 0x10
    char unk_014[8];
    GP(ArchiveEntry) entries;       // 0x1C
    S32 inMemory;                   // 0x20
    GP(void) memory;                // 0x24, the archive when inMemory is set
};
SIZE_CHECK(Archive, 0x28);

// FileStream::type
enum FileStreamType {
    kStreamFree = 0,
    kStreamLoose = 0x11,            // DvdFile of its own
    kStreamArchive = 0x12,          // part of the DvdFile of an archive
    kStreamNested = 0x13,           // part of the FileStream of an archive
    kStreamLooseInMemory = 0x21,
    kStreamArchiveInMemory = 0x22,
    kStreamNestedInMemory = 0x23
};

// Open file of the packed file system.
struct FileStream {
    S32 type;                       // 0x00, FileStreamType
    S32 size;                       // 0x04
    S32 flags;                      // 0x08, FileOpenFlags
    union {
        GP(void) file;              // 0x0C
        GP(DvdFile) dvd;
        GP(FileStream) stream;
    };
    union {
        GP(char) data;              // 0x10, contents when they are in memory
        S32 offset;                 // else the position in file
    };
    S32 pos;                        // 0x14
};
SIZE_CHECK(FileStream, 0x18);

// FileHandle::type
enum FileHandleType {
    kHandleFree = 0,
    kHandleStream = 1,
    kHandleDvd = 2
};

// Open file of either kind.
struct FileHandle {
    S32 type;                       // 0x00, FileHandleType
    union {
        S32 file;                   // 0x04
        GP(FileStream) stream;
        GP(DvdFile) dvd;
    };

    FileHandle() { type = kHandleFree; }
};
SIZE_CHECK(FileHandle, 8);

// File__Open: a file read into memory as a whole, or a file written through a 64 KB buffer.
struct File {
    enum { kRead = 0, kWrite = 1 };                         // mode of File__Open
    enum { kFromCurrent = 0, kFromEnd = 1, kFromStart = 2 };    // whence of File__Seek
    enum { kWriteBufferSize = 0x10000 };

    GP(char) data;                  // 0x00
    S32 ownsData;                   // 0x04
    S32 persistent;                 // 0x08, kept by File__DestroyAll unless all is 1
    S32 size;                       // 0x0C
    S32 pos;                        // 0x10
    GP(FileHandle) handle;          // 0x14, only when writing
    GP(char) writeBuffer;           // 0x18
    S32 writeCount;                 // 0x1C, bytes in writeBuffer
};
SIZE_CHECK(File, 0x20);

// Reads a text file as tokens (words or quoted strings, # starts a comment).
struct TableReader {
    GP(File) file;

    TableReader();                  // 0x801CEC80
    TableReader(const char* name);  // 0x801CEC8C
    ~TableReader();                 // 0x801CECC4
    bool IsOpen() { return file != 0; }
};
SIZE_CHECK(TableReader, 4);

// Name replacement of File__RemapPath; the list ends with a null pattern.
struct PathRemap {
    GP(const char) pattern;
    GP(const char) replacement;
};

// Block packed with zlib (Compress__PackBlock, Compress__UnpackBlock).
struct CompressedBlock {
    char magic[4];                  // 0x00, "CMP1"
    S32 size;                       // 0x04, unpacked
    S32 packedSize;                 // 0x08
    S32 checksum;                   // 0x0C, Hash__Buffer32 of the unpacked data
    S32 packedChecksum;             // 0x10
    char data[1];                   // 0x14
};
OFFSET_CHECK(CompressedBlock, data, 0x14);

// ---- Databases (.dbl files) ----

// Types of the chunks in a .dbl file, only those with a known meaning
enum ChunkType {
    kChunkModel20 = 0x20,           // 0x20, 0x21, 0x27: one model
    kChunkModel21 = 0x21,
    kChunkModels22 = 0x22,          // 0x22, 0x23, 0x28: table of models
    kChunkModels23 = 0x23,
    kChunkAiScript = 0x25,          // compiled script, from an .adb file
    kChunkAnimScript = 0x26,        // the same, from an .sdb file
    kChunkModel27 = 0x27,
    kChunkModels28 = 0x28,
    kChunkInstances = 0x60,
    kChunkInstanceGroups = 0x61,
    kChunkLodSets = 0x62,
    kChunkEmitterDefs = 0x64,
    kChunkParticles = 0x65,
    kChunkEffects = 0x66,
    kChunkMaterials = 0x67,
    kChunkSceneTree = 0x68,
    kChunkPartitionVolumes = 0x69,
    kChunkSwooshes = 0x6A,
    kChunkSwooshGenerators = 0x6C,
    kChunkTextures = 0x82,
    kChunkSurfaceTypes = 0x83,      // 0x83 to 0x8B, except 0x86 and 0x87: tables of names
    kChunkEmitterNames = 0x84,
    kChunkEffectNames = 0x85,
    kChunkTextures86 = 0x86,
    kChunkAnimatedTexture = 0x87,   // TextureAnimFile
    kChunkParticleNames = 0x88,
    kChunkSwooshNames = 0x8A,
    kChunkSwooshGeneratorNames = 0x8B,
    kChunkLevelEmitters = 0x90,     // the emitters that a level starts with
    kChunkKeyCurves = 0x92,
    kChunkAnimations = 0x100,
    kChunkMirrorTable = 0x101,      // bones of the other side
    kChunkMirrorGroups = 0x103,
    kChunkLights = 0x200,
    kChunkNamedPoints = 0x201,
    kChunkPaths = 0x203,
    kChunkInstanceItems = 0x205,
    kChunkTextureAnimations = 0x209,    // text: texture animations of the instances
    kChunkSoundBank = 0x302,
    kChunkXml = 0x400,
    kChunkLevelSettings = 0x402,    // values of a .env file, for a PropertyStream
    kChunkCutsceneScript = 0x403,
    kChunkPackedVariables = 0x404,  // values of the .var files of a world
    kChunkFile = 0x500,             // any other file, for File__Open
    kChunkEnvSounds = 0x600,
    kChunkEnvZones = 0x601,
    kChunkLightGlows = 0x608,
    kChunkWaterSurfaces = 0x610,
    kChunkDatabase = 0x998,         // the following chunks belong to the file named in the data
    kChunkSkipped = 0x999
};

// Start of a .dbl file.
struct DatabaseHeader {
    char prefixSize[8];             // 0x00, decimal, bytes before the real header
    char magic[8];                  // 0x08, "DB" or "GCN"
    S32 version;                    // 0x10, 0x100
    S32 flags;                      // 0x14
    S32 chunkCount;                 // 0x18
    S32 unk_01C;
};
SIZE_CHECK(DatabaseHeader, 0x20);

// DatabaseChunk::flags
enum DatabaseChunkFlags {
    kChunkDiscard = 1,              // the data is not kept in the file buffer
    kChunkNamed = 2,
    kChunkAligned = 8               // header padded to 0x20 (0x40 with a name) bytes
};

// Header of a chunk, 0xA bytes in the file without a name.
struct DatabaseChunk {
    U16 type;                       // 0x00, ChunkType
    U16 flags;                      // 0x02, DatabaseChunkFlags
    S32 size;                       // 0x04
    U16 unk_008;
    char name[0x36];                // 0x0A
};
SIZE_CHECK(DatabaseChunk, 0x40);

// DatabaseTable::flags
enum DatabaseTableFlags {
    kTablePointers = 1,
    kTableRecords = 2,
    kTableRelocated = 4,            // the offsets are pointers now
    kTableAligned = 8               // 16-byte header before the records
};

// Table of the items in a chunk, read with dblGetItem.
struct DatabaseTable {
    U16 count;                      // 0x00
    U16 flags;                      // 0x02, DatabaseTableFlags
    union {
        S32 stride;                 // 0x04, size of a record
        S32 offsets[1];             // from the start of the table, before Database__FixupPointerArray
        GP(void) items[1];
    };
};
SIZE_CHECK(DatabaseTable, 8);

// Loaded .dbl file, returned by dblLoad and dblFind.
struct DatabaseFile {
    U16 windGroup;                  // 0x00, from WindMgr__AllocateGroupId
    U16 particleGroup;              // 0x02, from ParticleMgr__AllocateGroupId
    GP(char) data;                  // 0x04, file buffer when it is kept
    S32 dataSize;                   // 0x08, used part of data
    S32 bufferSize;                 // 0x0C, bytes in data before the file was parsed
    unsigned persistent : 1;        // 0x10, unloaded only when forced
    unsigned isLevelFile : 1;       // set by Database__MarkLevelFile, never read
    unsigned unk_010_2 : 1;
    unsigned unk_010_3 : 5;
    char name[0x100];               // 0x11
};
SIZE_CHECK(DatabaseFile, 0x114);

typedef int (*DatabaseChunkFilter)(DatabaseChunk* chunk);
typedef int (*DatabaseChunkLoader)(char* data, DatabaseChunk* chunk, GP(char)* out, S32* size);

// Loader of an extra chunk type.
struct DatabaseChunkHandler {
    DatabaseChunkLoader load;
    U16 type;                       // 0x04
    char unk_006[6];
};
SIZE_CHECK(DatabaseChunkHandler, 0xC);

// DBFileMgr::flags
enum DBFileMgrFlags {
    kDbFileCompact = 2,             // move the rest of the buffer down after each chunk
    kDbFileKeepAlignment = 4,       // leave aligned chunks in place, also with kDbFileCompact
    kDbFileShrink = 8,              // give the freed end of the buffer back after each chunk
    kDbFileYield = 0x10,            // let other tasks run between chunks
    kDbFileLoadedOnly = 0x20        // LoadModelDBL uses only files that are loaded
};

// State of the .dbl loader (gDBFileMgr).
struct DBFileMgr {
    U32 flags;                      // 0x00, DBFileMgrFlags
    U32 flagStack[3];               // 0x04
    S32 flagDepth;                  // 0x10
    GP(char) data;                  // 0x14, file buffer
    GP(char) cur;                   // 0x18, read position
    S32 available;                  // 0x1C, bytes left
    S32 unk_020;
    S32 unk_024;
    S32 unk_028;
    DatabaseHeader header;          // 0x2C
    DatabaseChunk chunk;            // 0x4C, the current one
    GP(DatabaseChunkHandler) handlers;  // 0x8C
    S32 handlerCount;               // 0x90
    S32 error;                      // 0x94, 1 no data, 2 file missing or empty, 3 bad header
    GP(DatabaseFile) firstFile;     // 0x98
    GP(DatabaseFile) currentFile;   // 0x9C
    S32 levelLoading;               // 0xA0, as gLevelLoading, never read
    GFN(void, afterChunk, (void));  // 0xA4, called once after the current chunk; nothing sets it
};
SIZE_CHECK(DBFileMgr, 0xA8);
OFFSET_CHECK(DBFileMgr, header, 0x2C);
OFFSET_CHECK(DBFileMgr, handlers, 0x8C);
OFFSET_CHECK(DBFileMgr, currentFile, 0x9C);

// ---- Registry of loaded objects and their named parts ----

// DatabaseObjectEntry::kind
enum DatabaseObjectKind {
    kObjectModel = 9,               // ModelRef::model, registered under its file name
    kObjectDatabaseFile = 0xC,
    kObjectLodSet = 0xD,            // ModelRef::lods
    kObjectAnimScript = 0xF,        // code of an animation script
    kObjectFile = 0x12,
    kObjectCompressedBlock = 0x14
};

enum {
    kRecordName = 0xFFFD,           // DatabaseRecord::type of a file name of the object
    kRecordAny = 0xFFFE             // DatabaseQuery::type that accepts all
};

// DatabaseObjectEntry::flags
enum { kEntryPermanent = 4 };

// DatabaseRecord::flags
enum {
    kRecordOwnsData = 1,            // free data with the record
    kRecordPermanent = 2
};

// Part of a registered object: a chunk of a DatabaseFile, or a name.
struct DatabaseRecord {
    GP(DatabaseRecord) next;
    GP(char) data;                  // 0x04, the chunk or the name itself
    U16 type;                       // 0x08, ChunkType or kRecordName
    U16 flags;                      // 0x0A, kRecordOwnsData, kRecordPermanent
    char name[0x20];                // 0x0C
    S32 id;                         // 0x2C
    S32 size;                       // 0x30
};
SIZE_CHECK(DatabaseRecord, 0x34);

// The two lists have the layout of SList (game/list.h).
struct DatabaseRecordList {
    GP(DatabaseRecord) head;
    S32 linkOffset;
    GP(DatabaseRecord) tail;
};

// Registered object with its records.
struct DatabaseObjectEntry {
    GP(DatabaseObjectEntry) next;
    GP(void) object;                // 0x04
    U16 kind;                       // 0x08, DatabaseObjectKind
    U16 flags;                      // 0x0A, kEntryPermanent
    DatabaseRecordList records;     // 0x0C
};
SIZE_CHECK(DatabaseObjectEntry, 0x18);

struct DatabaseObjectList {
    GP(DatabaseObjectEntry) head;
    S32 linkOffset;
    GP(DatabaseObjectEntry) tail;
};

// Running search over objects (Database__FirstObject, Database__NextObject) and over records (Database__FindRecord, Database__NextRecord).
struct DatabaseQuery {
    GP(DatabaseObjectEntry) object; // 0x00, where to go on
    U16 objectKind;                 // 0x04
    GP(DatabaseRecord) record;      // 0x08, where to go on
    U16 type;                       // 0x0C
    GP(const char) name;            // 0x10
    S32 id;                         // 0x14
    GP(U16) outType;                // 0x18
    GP(GP(char)) outName;           // 0x1C
    GP(S32) outSize;                // 0x20
    GP(S32) outId;                  // 0x24
};
SIZE_CHECK(DatabaseQuery, 0x28);

// The registry (gDatabase).
struct Database {
    GP(DatabaseObjectEntry) objectPool; // 0x00
    DatabaseObjectList freeObjects; // 0x04
    DatabaseObjectList objects;     // 0x10
    S32 objectPoolSize;             // 0x1C
    GP(DatabaseRecord) recordPool;  // 0x20
    DatabaseRecordList freeRecords; // 0x24
    S32 recordPoolSize;             // 0x30
    DatabaseQuery query;            // 0x34
    S32 querySaved;                 // 0x5C
    DatabaseQuery savedQuery;       // 0x60
};
SIZE_CHECK(Database, 0x88);
OFFSET_CHECK(Database, query, 0x34);

// ---- Level data ----

// Entry of a chunk kChunkNamedPoints.
struct NamedPoint {
    Vec3f pos;
    char name[0x20];                // 0x0C
};
SIZE_CHECK(NamedPoint, 0x2C);

// PartitionVolume::flags
enum PartitionVolumeFlags {
    kVolumeSkipped = 1,             // not tested for the camera
    kVolumeActive = 2,              // shown: the camera is in it or in a neighbour, or in no volume and sees this one
    kVolumeLoaded = 4               // the scene tree is there; always set without a file
};

// Box of the level with the part of the scene tree that is shown while the camera is in it or in a neighbour
// (kChunkPartitionVolumes). The last one of a table can be boundless: it takes what is in none of the others.
struct PartitionVolume {
    struct Neighbour {
        union {
            S32 index;              // in the file
            GP(PartitionVolume) volume;
        };
        S32 unk_04;
    };
    Aabb bounds;                    // 0x00
    char name[0x20];                // 0x18
    GP(ObbShape) box;               // 0x38, made by PartitionVolume__Fixup
    Vec3f half;                     // 0x3C, size of the box
    char unk_048[0xC];
    Mtx33 rot;                      // 0x54
    Vec3f pos;                      // 0x78
    U32 flags;                      // 0x84, PartitionVolumeFlags
    union {
        U32 nodeIndex;              // 0x88, in the file: which child of the root
        GP(SceneNode) node;
    };
    S32 fileNumber;                 // 0x8C, of the Partition, -1 when it is a part of the level file
    U32 neighbourCount;             // 0x90
    Neighbour neighbours[1];        // 0x94
};
OFFSET_CHECK(PartitionVolume, box, 0x38);
OFFSET_CHECK(PartitionVolume, rot, 0x54);
OFFSET_CHECK(PartitionVolume, flags, 0x84);
OFFSET_CHECK(PartitionVolume, fileNumber, 0x8C);
OFFSET_CHECK(PartitionVolume, neighbours, 0x94);

// Part of the level that is loaded while the player comes near.
struct Partition {
    GP(Partition) prev;             // 0x00, link of the free list while unused
    GP(Partition) next;             // 0x04
    GP(PartitionVolume) volume;     // 0x08
    GP(DatabaseFile) database;      // 0x0C
    GP(void) collision;             // 0x10, result of CCollisionMgr__AddSection
    GP(char) buffer;                // 0x14
    S32 bufferSize;                 // 0x18
    F32 timeLeft;                   // 0x1C, seconds until it is unloaded when it is not wanted

    ~Partition();                   // Partition__Destroy, unloads the database or frees the buffer
};
SIZE_CHECK(Partition, 0x20);

typedef List<Partition> PartitionList;
SIZE_CHECK(PartitionList, 0x10);

// Free-list pool of partitions.
struct PartitionPool : NodePool<Partition> {
    PartitionPool(int perBlock, int initial) : NodePool<Partition>(perBlock, initial) {}
    // NodePool::Grow, but with one return for both failures: the inlined code of Alloc needs it.
    int Grow(int count)
    {
        GP(Partition) block = PORT_NEW_ARR(Partition, count);
        if (!block || !blocks->Add(block)) return 0;
        Partition* first;
        Partition* last;
        Partition* p = block;
        for (unsigned i = 0; i < (unsigned)count; i++) {
            if (i == 0) first = p;
            if ((int)i == count - 1) last = p;
            Partition* following = p + 1;
            p->prev = following;
            p = following;
        }
        last->prev = head;
        head = first;
        return 1;
    }
    Partition* Alloc()
    {
        if (!blocks) Init(perBlock);
        if (!head) {
            if (!perBlock || !Grow(perBlock)) return 0;
        }
        Partition* p = head;
        head = p->prev;
        return p;
    }
    Partition* New()
    {
        Partition* p = Alloc();
        if (!p) return 0;
        p->database = 0;
        p->buffer = 0;
        return p;
    }
    void Free(Partition* p)
    {
        if (p) {
            p->~Partition();
            p->prev = head;
            head = p;
        }
    }
};

struct PartitionCallback {
    GP(PartitionCallback) prev;
    GP(PartitionCallback) next;     // 0x04
    GFN(void, func, (void*));       // 0x08
    GP(void) arg;                   // 0x0C
};
typedef List<PartitionCallback> PartitionCallbackList;

// Directory that models are loaded from, the level's own database, and its partitions.
struct LoadContext {
    GP(char) path;                  // 0x00, current directory, ends with a separator
    GP(char) previousPath;          // 0x04, saved by LoadContext__PushPath
    GP(char) previousPath2;         // 0x08
    GP(char) unusedArgument;        // 0x0C, default for an argument of the load functions, which they do not use
    GP(DatabaseFile) database;      // 0x10
    char name[0x100];               // 0x14, start of the paths of the partition files: that of database, cut 5 characters after the directory
    PartitionList loaded;           // 0x114
    PartitionList wanted;           // 0x124
    PartitionList toRead;           // 0x134
    PartitionList toLoad;           // 0x144, read into their buffers
    S32 changed;                    // 0x154, run the callbacks at the end of the update
    GP(Partition) reading;          // 0x158
    GP(Partition) loading;          // 0x15C
    GP(PartitionPool) pool;         // 0x160
    GP(FileHandle) readHandle;      // 0x164
    PartitionCallbackList callbacks;    // 0x168

    LoadContext();                  // 0x801CA9A4
    ~LoadContext();                 // 0x801CAA44
};
SIZE_CHECK(LoadContext, 0x178);
OFFSET_CHECK(LoadContext, loaded, 0x114);
OFFSET_CHECK(LoadContext, reading, 0x158);
OFFSET_CHECK(LoadContext, callbacks, 0x168);

// Reader of the level settings (Worlds\\NAME\\NAME.env). The file holds the values without their names.
struct PropertyStream {
    GP(char) cursor;                // next value, 0 when no file is open
    GP(char) start;                 // 0x04
    S32 passDone;                   // 0x08, 0 while the environment makes a pass over the actors; never read
    S32 restart;                    // 0x0C

    PropertyStream();
    ~PropertyStream() {}
    int IsOpen() const { return cursor != 0; }
    char* Cursor() const { return cursor; }
};
SIZE_CHECK(PropertyStream, 0x10);

// What the reader gives when no file is open.
#define kNoSetting 3.39e38f
enum { kNoIntSetting = 0x7FFFFFFF };

extern "C" {
extern LoadContext gDataPath;
extern PropertyStream gAttrReader;     // the only one

extern S32 gFileError;              // FileError
extern S32 gUseGcnDataDir;          // prefix names with DATA_GCN or DATA
extern char gDataRoot[];         // root directory of File__BuildPath
extern List<DvdFile> gOpenDiscFiles;  // the open disc files

extern GP(Archive) gArchives;
extern S32 gArchiveCount;            // number of archives
extern GP(FileStream) gFileStreams;
extern S32 gFileStreamCount;            // number of streams
extern S32 gUnusedStreamValue;            // only ever cleared, by FileStream__ShutdownPools
extern S32 gArchiveSearchOrder;            // ArchiveSearch
extern S32 gFileHandleCount;            // number of handles
extern GP(FileHandle) gFileHandles;
extern GP(ArchiveRecord) gArchiveRecords;
extern S32 gArchiveRecordCount;            // number of archive records
extern GP(FileHandle) gOpenedFilesLog; // log of the opened files
extern S32 gStreamBytesRead;            // bytes read through streams
extern GP(PathRemap) gPathRemaps;

extern DBFileMgr gDBFileMgr;
extern S32 gSwapDatabase;            // the numbers in the file that is loaded are little-endian
extern Database gDatabase;
}

extern "C" {
char* Database__GetChunkName(DatabaseChunk* chunk);
char* Database__FindInCurrentFile(int type, const char* name, S32* outSize);
}
// The table with the name of `chunk` in the same file.
static inline DatabaseTable* FindTable(int type, DatabaseChunk* chunk)
{
    return (DatabaseTable*)Database__FindInCurrentFile(type, Database__GetChunkName(chunk), 0);
}

#endif
