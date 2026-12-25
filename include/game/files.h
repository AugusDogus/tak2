#ifndef GAME_FILES_H
#define GAME_FILES_H
// The file layer, from the bottom up: DvdFile (one file on the disc), Archive and FileStream (files packed in archives),
// FileHandle (either of the two), File (whole file in memory, or a buffered writer), then the .dbl databases and the
// LoadContext that finds a level's data in them. The type names are descriptive.
#include "port/types.h"
#include "game/check.h"

struct FileStream;
struct FileHandle;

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
    char info[0x2C];                // 0x28, start of the DVDFileInfo (0x3C bytes) for the DVD library
    GP(DvdFile) self;               // 0x54, userData of the DVDFileInfo
    S32 startAddr;                  // 0x58
    S32 length;                     // 0x5C
    GP(void) callback;              // 0x60, end of the DVDFileInfo
    S32 alignedSize;                // 0x64, part of readSize read directly into buffer
    S32 restSize;                   // 0x68, rest, read through a 32-byte block
    S32 unk_06C;                    // -1
};
SIZE_CHECK(DvdFile, 0x70);
OFFSET_CHECK(DvdFile, self, 0x54);
OFFSET_CHECK(DvdFile, alignedSize, 0x64);

// The open disc files (lbl_803D40B4).
struct DvdFileList {
    GP(DvdFile) head;
    GP(DvdFile) tail;
    S32 unk_008;
    S32 count;                      // 0x0C
};
SIZE_CHECK(DvdFileList, 0x10);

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

// Archive::searchOrder and the default lbl_804055F4
enum ArchiveSearch {
    kArchiveLooseFirst = 0,
    kArchiveLooseLast = 1,
    kArchiveOnly = 2,
    kArchiveDefault = 3
};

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

// File__Open_801BF5C4: a file read into memory as a whole, or a file written through a 64 KB buffer.
struct File {
    enum { kRead = 0, kWrite = 1 };                         // mode of File__Open_801BF5C4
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
    kChunkModel27 = 0x27,
    kChunkModels28 = 0x28,
    kChunkInstances = 0x60,
    kChunkLodSets = 0x62,
    kChunkParticleDefs = 0x66,
    kChunkSceneTree = 0x68,
    kChunkPartitionVolumes = 0x69,
    kChunkTextures = 0x82,
    kChunkTextures86 = 0x86,
    kChunkKeyCurves = 0x92,
    kChunkAnimations = 0x100,
    kChunkNamedPoints = 0x201,
    kChunkPaths = 0x203,
    kChunkXml = 0x400,
    kChunkFile = 0x500,             // any other file, for File__Open_801BF5C4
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
    S32 unk_00C;
    unsigned persistent : 1;        // 0x10, unloaded only when forced
    unsigned unk_010_1 : 1;         // set by fn_8027534C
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

// State of the .dbl loader (lbl_803D6DE0).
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
    S32 unk_0A0;
    GFN(void, afterChunk, (void));  // 0xA4, called once after the current chunk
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
    kObjectFile = 0x12,
    kObjectCompressedBlock = 0x14
};

enum {
    kRecordName = 0xFFFD,           // DatabaseRecord::type of a file name of the object
    kRecordAny = 0xFFFE             // DatabaseQuery::type that accepts all
};

// Part of a registered object: a chunk of a DatabaseFile, or a name.
struct DatabaseRecord {
    GP(DatabaseRecord) next;
    GP(char) data;                  // 0x04, the chunk or the name itself
    U16 type;                       // 0x08, ChunkType or kRecordName
    U16 flags;                      // 0x0A, 1: free data with the record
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
    U16 flags;                      // 0x0A
    DatabaseRecordList records;     // 0x0C
};
SIZE_CHECK(DatabaseObjectEntry, 0x18);

struct DatabaseObjectList {
    GP(DatabaseObjectEntry) head;
    S32 linkOffset;
    GP(DatabaseObjectEntry) tail;
};

// Running search over objects (Database__FirstObject, Database__NextObject) and over records (Database__FindObjectByType, Database__NextRecord).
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

// The registry (lbl_803D6D58).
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

// Partition volume of a chunk kChunkPartitionVolumes, only the fields of the loader.
struct PartitionVolume {
    char unk_000[0x84];
    U32 flags;                      // 0x84, 4: loaded
    S32 unk_088;
    S32 fileNumber;                 // 0x8C
};
OFFSET_CHECK(PartitionVolume, fileNumber, 0x8C);

// Part of the level that is loaded while the player comes near.
struct Partition {
    GP(Partition) prev;             // 0x00, link of the free list while unused
    GP(Partition) next;             // 0x04
    GP(PartitionVolume) volume;     // 0x08
    GP(DatabaseFile) database;      // 0x0C
    S32 collision;                  // 0x10, result of CCollisionMgr__AddSection
    GP(char) buffer;                // 0x14
    S32 bufferSize;                 // 0x18
    F32 timeLeft;                   // 0x1C, seconds until it is unloaded when it is not wanted
};
SIZE_CHECK(Partition, 0x20);

struct PartitionList {
    GP(Partition) head;
    GP(Partition) tail;
    S32 owns;                       // 0x08, delete a node when it is removed
    S32 count;                      // 0x0C
};
SIZE_CHECK(PartitionList, 0x10);

struct PartitionPool;               // free-list pool of Partition nodes

struct PartitionCallback {
    GP(PartitionCallback) prev;
    GP(PartitionCallback) next;     // 0x04
    GFN(void, func, (void*));       // 0x08
    GP(void) arg;                   // 0x0C
};
struct PartitionCallbackList {
    GP(PartitionCallback) head;
    GP(PartitionCallback) tail;
    S32 owns;                       // 0x08
    S32 count;                      // 0x0C
};

// Directory that models are loaded from, the level's own database, and its partitions.
struct LoadContext {
    GP(char) path;                  // 0x00, current directory, ends with a separator
    GP(char) previousPath;          // 0x04, saved by LoadContext__PushPath
    GP(char) previousPath2;         // 0x08
    GP(char) unk_00C;               // default for an argument of the load functions, which they do not use
    GP(DatabaseFile) database;      // 0x10
    char name[0x100];               // 0x14, path of database without extension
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
};
SIZE_CHECK(LoadContext, 0x178);
OFFSET_CHECK(LoadContext, loaded, 0x114);
OFFSET_CHECK(LoadContext, reading, 0x158);
OFFSET_CHECK(LoadContext, callbacks, 0x168);

extern "C" {
extern LoadContext gDataPath;
extern GP(DatabaseFile) gLevelDbl[];    // the same word as gDataPath.database

extern S32 gFileError;              // FileError
extern S32 gUseGcnDataDir;          // prefix names with DATA_GCN or DATA
extern char lbl_803A6960[];         // root directory of File__BuildPath
extern char lbl_803D3CA0[];         // last name under DATA_GCN
extern char lbl_803D3DA0[];         // last name under DATA
extern DvdFileList lbl_803D40B4;
extern char lbl_803D48C0[];         // aligned block for the end of a disc read

extern GP(Archive) lbl_804055E0;
extern S32 lbl_804055E4;            // number of archives
extern GP(FileStream) lbl_804055E8;
extern S32 lbl_804055EC;            // number of streams
extern S32 lbl_804055F4;            // ArchiveSearch
extern S32 lbl_8040560C;            // number of handles
extern GP(FileHandle) lbl_80405610;
extern GP(FileHandle) lbl_8040561C; // log of the opened files
extern S32 lbl_80405620;            // bytes read through streams
extern GP(PathRemap) lbl_80405680;

extern DBFileMgr lbl_803D6DE0;
extern Database lbl_803D6D58;
}

#endif
