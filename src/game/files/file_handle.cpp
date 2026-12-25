// File handles: one interface to files in the archives (FileStream) and loose files on the disc (DvdFile).
#define OWNS_801B8D10
#include "game/functions.h"
#include "game/files.h"

extern "C" {
extern const char _ctype_[];                        // character classes of the C library; bit 0: upper case
int OSDisableInterrupts();
void OSRestoreInterrupts(int enabled);
int OSDisableScheduler();
int OSEnableScheduler();

FileHandle* FileHandle__AllocSlot();
int FileHandle__GetSize(FileHandle* handle);
int FileHandle__Read(FileHandle* handle, void* buffer, int size, S32* outError);
int FileHandle__Write(FileHandle* handle, const void* data, int size, S32* outError);
int FileHandle__Close(FileHandle* handle, int);
int FileHandle__OpenPath(FileHandle* handle, const char* name, S32* outError, int flags);

int DvdFile__Open(const char* path, GP(DvdFile)* out, int flags);
void DvdFile__Close(DvdFile* file);
int DvdFile__Seek(DvdFile* file, int pos);
int DvdFile__GetSize(DvdFile* file);
int DvdFile__Read(void* buffer, int size, DvdFile* file);
int DvdFile__Write(const void* data, int size, DvdFile* file);
int DvdFile__WaitForCompletion(DvdFile* file, int wait, GP(void)* outBuffer, S32* outSize, S32* outError);
void MemHeap__SetAllocFromFront(int fromFront);
}

inline int ToLower(int c) { return (_ctype_ + 1)[(unsigned)c] & 1 ? c - 'A' + 'a' : c; }

inline int InUse(const FileHandle* handle) {
    int used = 1;
    if (handle->type == kHandleFree) used = 0;
    return used;
}

extern "C" {
// flags: FileOpenFlags. Returns 0 after an error.
FileHandle* FileHandle__Open(const char* name, S32* outError, int flags) {
    FileHandle* handle = FileHandle__AllocSlot();
    if (!handle) {
        if (outError) *outError = gFileError;
    } else {
        if (FileHandle__OpenPath(handle, name, outError, flags)) return handle;
    }
    return 0;
}

// Allocates memory for a whole file and starts to read it. Poll the result with FileHandle__WaitForCompletion.
FileHandle* UberFile__OpenAsync(const char* name, GP(void)* outBuffer, S32* outSize) {
    FileHandle* handle = FileHandle__Open(name, 0, kFileOpenAsync);
    if (!handle) {
        DebugPrintf("Can't open uber file %s for async load (will load raw file instead).", name);
        Debug__ReportMissingFile((int)name, 1);
    } else {
        int enabled = OSDisableInterrupts();
        OSDisableScheduler();
        OSRestoreInterrupts(enabled);
        *outSize = FileHandle__GetSize(handle);
        MemHeap__SetAllocFromFront(1);
        *outBuffer = MemAlloc(*outSize, 0x20);
        MemHeap__SetAllocFromFront(0);
        enabled = OSDisableInterrupts();
        OSEnableScheduler();
        OSRestoreInterrupts(enabled);
        if (*outBuffer) {
            FileHandle__Read(handle, *outBuffer, *outSize, 0);
            return handle;
        }
        FileHandle__Close(handle, 0);
    }
    return 0;
}

int FileHandle__GetLastError() { return gFileError; }

// First free handle of the pool, or 0 with kFileNoFreeHandle.
FileHandle* FileHandle__AllocSlot() {
    for (int i = 0; i < lbl_8040560C; i++) {
        FileHandle* handle = lbl_80405610 + i;
        if (!InUse(handle)) return handle;
    }
    gFileError = kFileNoFreeHandle;
    return 0;
}

// Adds the name of an opened file to the log, if there is one: without a leading "\" or ".\", in lower case, with backslashes.
void FileHandle__LogOpenedFile(const char* path) {
    char line[0x100];
    if (lbl_8040561C) {
        if (path[0] == '\\') path += 1;
        else if (path[0] == '.' && path[1] == '\\') path += 2;
        int length = strlen(path);
        int i;
        for (i = 0; i < length; i++) {
            char c = path[i];
            if (c == '/') line[i] = '\\';
            else line[i] = ToLower(c);
        }
        line[i] = 0;
        FileHandle__Write(lbl_8040561C, line, length, 0);
        FileHandle__Write(lbl_8040561C, "\r\n", 2, 0);
    }
}

// Size of the file in bytes.
int FileHandle__GetSize(FileHandle* handle) {
    if (handle->type == kHandleStream) return FileStream__GetSize(handle->file);
    return DvdFile__GetSize(handle->dvd);
}

// Moves to a position counted from the start of the file.
int FileHandle__Seek(FileHandle* handle, int pos) {
    if (handle->type == kHandleStream) return FileStream__Seek(handle->stream, pos, 2);
    return DvdFile__Seek(handle->dvd, pos);
}

// Returns 1 if all bytes were read, or if the read was started in an asynchronous file.
int FileHandle__Read(FileHandle* handle, void* buffer, int size, S32* outError) {
    int ok;
    if (handle->type == kHandleStream) ok = FileStream__Read(buffer, size, handle->stream) == size;
    else ok = DvdFile__Read(buffer, size, handle->dvd);
    if (ok) return 1;
    if (outError) *outError = gFileError;
    return 0;
}

// Always fails: neither kind of file can be written on the GameCube.
int FileHandle__Write(FileHandle* handle, const void* data, int size, S32* outError) {
    if (handle->type == kHandleStream) {
    failed:         // the shared return has to stand here
        return 0;
    }
    if (DvdFile__Write(data, size, handle->dvd)) return 1;
    if (outError) *outError = gFileError;
    goto failed;
}

// Returns 1 when the pending operation is finished. See DvdFile__WaitForCompletion.
int FileHandle__WaitForCompletion(FileHandle* handle, int wait, GP(void)* outBuffer, S32* outSize, S32* outError) {
    if (handle->type == kHandleStream) {
        DvdFile* file = (DvdFile*)FileStream__GetUnderlyingHandle((char*)handle->stream);
        return DvdFile__WaitForCompletion(file, wait, outBuffer, outSize, outError);
    }
    return DvdFile__WaitForCompletion(handle->dvd, wait, outBuffer, outSize, outError);
}

// The callers pass 0 as a second argument, which is not used.
int FileHandle__Close(FileHandle* handle, int) {
    if (handle->type == kHandleStream) FileStream__Close(handle->file);
    else DvdFile__Close(handle->dvd);
    handle->type = kHandleFree;
    return 1;
}

int FileHandle__OpenPath(FileHandle* handle, const char* name, S32* outError, int flags) {
    int ok;
    if (flags & kFileOpenLoose) {
        ok = DvdFile__Open(File__GetGcnDataPath((int)name), &handle->dvd, flags);
        if (ok) handle->type = kHandleDvd;
    } else {
        int stream = FileStream__Open(0, (int)name, 0, flags);
        ok = 0;
        handle->file = stream;
        if (stream) {
            ok = 1;
            handle->type = kHandleStream;
        }
    }
    if (ok) return 1;
    if (outError) *outError = gFileError;
    return 0;
}
}
