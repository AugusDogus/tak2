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
int fn_801B7C34();
int fn_801B7C58(Archive* owner, const char* name);
FileStream* fn_801B7C98(Archive* owner, const char* name, int load, int flags);
int fn_801B7CB8(void* out, int size, FileStream* stream);
int fn_801B7F1C(FileStream* stream);
int fn_801B7F34(FileStream* stream);

void fn_801B8A90(int handles) {
    lbl_8040560C = handles;
    if (!handles) {
        lbl_80405610 = 0;
    } else {
        void* memory = MemAlloc(handles * sizeof(FileHandle), 8);
        lbl_80405610 = new (memory) FileHandle[lbl_8040560C];
    }
    int archives = fn_801B7C34();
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
void fn_801B8B48(const char* name) { fn_801B9918((int)name); }

// Path of a file under DATA_GCN. The text is valid until the next call.
char* fn_801B8B68(const char* name) {
    File_BuildPath((int)name, lbl_803D3CA0, 1);
    return lbl_803D3CA0;
}

// Path of a file under DATA. The text is valid until the next call.
char* fn_801B8BA0(const char* name) {
    File_BuildPath((int)name, lbl_803D3DA0, 0);
    return lbl_803D3DA0;
}

void fn_801B8BD8(int on) { gUseGcnDataDir = on; }

int fn_801B8BE0() { return gUseGcnDataDir; }

// Whether the file exists, loose or in an archive.
int fn_801B8BE8(const char* name) { return fn_801B7C58(0, name); }

// Reads a whole file into a new block of memory that the caller frees; 0 after an error. Both outputs may be null.
char* File__LoadToBuffer(FileStream* file, int* outSize, int* outError) {
    char* data;
    Profiler_Start(PROFILE_FILE_LOAD);
    // The parameter is the name of the file; the variable then holds the open stream.
    file = fn_801B7C98(0, (const char*)file, 0, 0);
    if (!file) {
        if (outSize) *outSize = 0;
    } else {
        int size;
        if (!outSize) outSize = &size;
        *outSize = fn_801B7F1C(file);
        if (*outSize > 0) {
            data = (char*)MemAlloc(*outSize, 0x20);
            if (!data) {
                fn_801B7F34(file);
                Profiler_Stop(PROFILE_FILE_LOAD);
                return 0;
            }
            if (fn_801B7CB8(data, *outSize, file) == *outSize) goto loaded;
            MemFree(data);
        }
        fn_801B7F34(file);
    }
    if (outError) *outError = gFileError;
    Profiler_Stop(PROFILE_FILE_LOAD);
    return 0;
loaded:
    fn_801B7F34(file);
    Profiler_Stop(PROFILE_FILE_LOAD);
    return data;
}
}
