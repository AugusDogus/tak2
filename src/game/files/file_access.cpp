// Pool of file handles, the data directories, and loading of whole files.
#include "game/functions.h"
#include "game/files.h"

inline void* operator new[](unsigned, void* at) { return at; }

extern "C" {
void FileHandle__InitializePool(int handles) {
    gFileHandleCount = handles;
    if (!handles) {
        gFileHandles = 0;
    } else {
        void* memory = MemAlloc(handles * sizeof(FileHandle), 8);
        gFileHandles = new (memory) FileHandle[gFileHandleCount];
    }
    int archives = Archive__GetPoolSize();
    gArchiveRecordCount = archives;
    if (!archives) {
        gArchiveRecords = 0;
    } else {
        ArchiveRecord* records = (ArchiveRecord*)MemAlloc(archives * sizeof(ArchiveRecord), 8);
        gArchiveRecords = records;
        for (int i = 0; i < gArchiveRecordCount; i++) records[i].unk_080 = 0;
    }
    gFileError = kFileOk;
}

// Stores the name of the game, "Tak 2: The Staff of Dreams".
void File__SetGameName(const char* name) { App__SetTitle(name); }

// Path of a file under DATA_GCN. The text is valid until the next call.
char* File__GetGcnDataPath(const char* name) {
    File__BuildPath(name, gGcnDataPath, 1);
    return gGcnDataPath;
}

// Path of a file under DATA. The text is valid until the next call.
char* File__GetDataPath(const char* name) {
    File__BuildPath(name, gCommonDataPath, 0);
    return gCommonDataPath;
}

void File__SetUseGcnDataDir(int on) { gUseGcnDataDir = on; }

int File__GetUseGcnDataDir() { return gUseGcnDataDir; }

// Whether the file exists, loose or in an archive.
int File__Exists_801B8BE8(const char* name) { return FileStream__Exists(0, name); }
}

static inline FileStream* AsStream(const char* variable) { return (FileStream*)variable; }

extern "C" {
// Reads a whole file into a new block of memory that the caller frees; 0 after an error. Both outputs may be null.
char* File__LoadToBuffer(const char* name, S32* outSize, S32* outError) {
    char* data;
    Profiler__Start(PROFILE_FILE_LOAD);
    // From here on the variable of the name holds the open stream: a second variable gives other code.
    name = (const char*)FileStream__Open(0, name, 0, 0);
    if (!name) {
        if (outSize) *outSize = 0;
    } else {
        S32 size;
        if (!outSize) outSize = &size;
        *outSize = FileStream__GetSize(AsStream(name));
        if (*outSize > 0) {
            data = (char*)MemAlloc(*outSize, 0x20);
            if (!data) {
                FileStream__Close(AsStream(name));
                Profiler__Stop(PROFILE_FILE_LOAD);
                return 0;
            }
            if (FileStream__Read(data, *outSize, AsStream(name)) == *outSize) goto loaded;
            MemFree(data);
        }
        FileStream__Close(AsStream(name));
    }
    if (outError) *outError = gFileError;
    Profiler__Stop(PROFILE_FILE_LOAD);
    return 0;
loaded:
    FileStream__Close(AsStream(name));
    Profiler__Stop(PROFILE_FILE_LOAD);
    return data;
}
}
