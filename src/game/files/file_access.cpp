// Pool of file handles, the data directories, and loading of whole files.
#define OWNS_801B76F4
#include "game/functions.h"
#include "game/files.h"

// One exists for each archive. Only the code that clears unk_080 is known.
struct ArchiveRecord {
    char unk_000[0x80];
    S32 unk_080;
};
SIZE_CHECK(ArchiveRecord, 0x84);

inline void* operator new[](unsigned, void* at) { return at; }

extern "C" {
extern GP(ArchiveRecord) lbl_80405614;
extern S32 lbl_80405618;            // number of them
int Archive__GetPoolSize();
int FileStream__Exists(Archive* owner, const char* name);
FileStream* FileStream__Open(Archive* owner, const char* name, int load, int flags);
int FileStream__Read(void* out, int size, FileStream* stream);
int FileStream__GetSize(FileStream* stream);
int FileStream__Close(FileStream* stream);

void FileHandle__InitializePool(int handles) {
    lbl_8040560C = handles;
    if (!handles) {
        lbl_80405610 = 0;
    } else {
        void* memory = MemAlloc(handles * sizeof(FileHandle), 8);
        lbl_80405610 = new (memory) FileHandle[lbl_8040560C];
    }
    int archives = Archive__GetPoolSize();
    lbl_80405618 = archives;
    if (!archives) {
        lbl_80405614 = 0;
    } else {
        ArchiveRecord* records = (ArchiveRecord*)MemAlloc(archives * sizeof(ArchiveRecord), 8);
        lbl_80405614 = records;
        for (int i = 0; i < lbl_80405618; i++) records[i].unk_080 = 0;
    }
    gFileError = kFileOk;
}

// Stores the name of the game, "Tak 2: The Staff of Dreams".
void File__SetGameName(const char* name) { App__SetTitle((int)name); }

// Path of a file under DATA_GCN. The text is valid until the next call.
char* File__GetGcnDataPath(const char* name) {
    File__BuildPath((int)name, lbl_803D3CA0, 1);
    return lbl_803D3CA0;
}

// Path of a file under DATA. The text is valid until the next call.
char* File__GetDataPath(const char* name) {
    File__BuildPath((int)name, lbl_803D3DA0, 0);
    return lbl_803D3DA0;
}

void File__SetUseGcnDataDir(int on) { gUseGcnDataDir = on; }

int File__GetUseGcnDataDir() { return gUseGcnDataDir; }

// Whether the file exists, loose or in an archive.
int File__Exists_801B8BE8(const char* name) { return FileStream__Exists(0, name); }

// Reads a whole file into a new block of memory that the caller frees; 0 after an error. Both outputs may be null.
char* File__LoadToBuffer(FileStream* file, int* outSize, int* outError) {
    char* data;
    Profiler__Start(PROFILE_FILE_LOAD);
    // The parameter is the name of the file; the variable then holds the open stream.
    file = FileStream__Open(0, (const char*)file, 0, 0);
    if (!file) {
        if (outSize) *outSize = 0;
    } else {
        int size;
        if (!outSize) outSize = &size;
        *outSize = FileStream__GetSize(file);
        if (*outSize > 0) {
            data = (char*)MemAlloc(*outSize, 0x20);
            if (!data) {
                FileStream__Close(file);
                Profiler__Stop(PROFILE_FILE_LOAD);
                return 0;
            }
            if (FileStream__Read(data, *outSize, file) == *outSize) goto loaded;
            MemFree(data);
        }
        FileStream__Close(file);
    }
    if (outError) *outError = gFileError;
    Profiler__Stop(PROFILE_FILE_LOAD);
    return 0;
loaded:
    FileStream__Close(file);
    Profiler__Stop(PROFILE_FILE_LOAD);
    return data;
}
}
