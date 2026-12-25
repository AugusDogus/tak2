// Files on the disc: opening, asynchronous reads, waiting for them, and the paths of the data directories.
#define OWNS_801B8D10
#include "game/functions.h"
#include "game/array.h"
#include "game/engine.h"
#include "game/files.h"
#include "game/offset.h"

enum {
    kDvdBlockSize = 0x20,           // the drive reads whole blocks of this size
    kDvdReadPriority = 2,
    kDvdCanceled = -3               // result of a canceled read
};

extern "C" {
extern char lbl_803A6A60[];         // name of the game, "App Title" until it is set

typedef void (*DvdCallback)(int result, char* info);
int DVDConvertPathToEntrynum(const char* path);
int DVDClose(void* info);
int DVDReadAsyncPrio(void* info, void* buffer, int size, int offset, DvdCallback callback, int priority);
int DVDGetCommandBlockStatus(void* info);
int DVDGetDriveStatus();
void DCStoreRange(void* start, int size);

void FileHandle__LogOpenedFile(const char* path);
void DvdFile__ReadCallback(int result, char* info);
int DVD__MapStatusToFileError(int status, int other);
int DvdFile__PollStatus(DvdFile* file, S32* outTransferred);
int DvdFile__WaitForCompletion(DvdFile* file, int wait, GP(void)* outBuffer, S32* outSize, S32* outError);
DvdFile* DvdFile__Create();
void DvdFile__Destroy(DvdFile* file);
}

// Ends an operation that the drive did not accept.
inline void SetReadError(DvdFile* file) {
    file->operation = kDvdNone;
    file->busy = 0;
    gFileError = DVD__MapStatusToFileError(DVDGetCommandBlockStatus(file->info), kFileReadFailed);
    file->error = gFileError;
}

inline int OpenOnDisc(const char* path, DvdFile* file) {
    int entry = DVDConvertPathToEntrynum(path);
    if (entry != -1 && DVDFastOpen(entry, file->info)) return 1;
    return 0;
}

extern "C" {
DvdFile* DvdFile__New() { return new DvdFile; }

// Opens a file by its full path on the disc.
int DvdFile__Open(const char* path, GP(DvdFile)* out, int flags) {
    gFileError = kFileOk;
    *out = 0;
    DvdFile* file = DvdFile__Create();
    if (out) {
        file->pos = 0;
        file->busy = 0;
        file->operation = kDvdNone;
        file->flags = flags;
        file->unk_06C = -1;
        if (OpenOnDisc(path, file)) {
            file->self = file;
            file->size = file->length;
            *out = file;
            FileHandle__LogOpenedFile(path);
            return 1;
        }
        DvdFile__Destroy(file);
    }
    gFileError = kFileNotFound;
    return 0;
}

void DvdFile__Close(DvdFile* file) {
    gFileError = kFileOk;
    DVDClose(file->info);
    DvdFile__Destroy(file);
}

// Moves to a position from the start of the file, which must be a multiple of 4. The drive itself is not involved.
int DvdFile__Seek(DvdFile* file, int pos) {
    if (file->busy) {
        gFileError = kFileBusy;
        file->error = kFileBusy;
        return 0;
    }
    gFileError = kFileOk;
    file->operation = kDvdSeek;
    file->busy = 0;
    file->error = kFileOk;
    if (pos == file->pos) {
        if (!(file->flags & kFileOpenAsync)) file->operation = kDvdNone;
        return 1;
    }
    if (pos > file->size) {
        file->operation = kDvdNone;
        gFileError = kFileBadOffset;
        file->error = kFileBadOffset;
        return 0;
    }
    if ((pos & 3) != 0) {
        gFileError = kFileBadOffset;
        file->operation = kDvdNone;
        return 0;
    }
    file->pos = pos;
    if (file->flags & kFileOpenAsync) return 1;
    return DvdFile__WaitForCompletion(file, -1, 0, 0, 0);
}

// Size of the file in bytes.
int DvdFile__GetSize(DvdFile* file) {
    gFileError = kFileOk;
    return file->size;
}

// Reads from the current position. Whole blocks go directly into the buffer, the rest through lbl_803D48C0.
int DvdFile__Read(void* buffer, int size, DvdFile* file) {
    if (file->busy) {
        gFileError = kFileBusy;
        file->error = kFileBusy;
        return 0;
    }
    gFileError = kFileOk;
    file->busy = 1;
    file->operation = kDvdRead;
    file->error = kFileOk;
    int alignedSize = size & ~(kDvdBlockSize - 1);
    file->buffer = buffer;
    file->readSize = size;
    file->restSize = size - alignedSize;
    file->alignedSize = alignedSize;
    if (file->alignedSize == 0) {
        file->restSize = 0;
        if (!DVDReadAsyncPrio(file->info, lbl_803D48C0, kDvdBlockSize, file->pos, DvdFile__ReadCallback, kDvdReadPriority)) SetReadError(file);
    } else {
        if (!DVDReadAsyncPrio(file->info, buffer, alignedSize, file->pos, DvdFile__ReadCallback, kDvdReadPriority)) SetReadError(file);
    }
    if (file->flags & kFileOpenAsync) return 1;
    return DvdFile__WaitForCompletion(file, -1, 0, 0, 0);
}

// Always fails: the disc cannot be written.
int DvdFile__Write(const void* data, int size, DvdFile* file) {
    if (file->busy != 0) {
        gFileError = kFileBusy;
        file->error = kFileBusy;
        return 0;
    }
    file->buffer = (void*)data;
    file->readSize = size;
    file->operation = kDvdNone;
    gFileError = kFileWriteFailed;
    file->error = kFileWriteFailed;
    return 0;
}

// Called by the DVD library at the end of a read: starts the read of the last block, or copies it into the buffer.
void DvdFile__ReadCallback(int result, char* info) {
    DvdFile* file = OFF(GP(DvdFile), info, 0x2C);       // DVDFileInfo::userData
    if (result < 0) {
        file->busy = 0;
        if (result == kDvdCanceled) return;
        int error = DVD__MapStatusToFileError(result, kFileReadFailed);
        gFileError = error;
        file->error = error;
        return;
    }
    int restSize = file->restSize;
    if (restSize != 0) {
        DVDReadAsyncPrio(info, lbl_803D48C0, kDvdBlockSize, file->pos + file->alignedSize, DvdFile__ReadCallback, kDvdReadPriority);
        file->restSize = 0;
        return;
    }
    int done = file->alignedSize;
    int size = file->readSize;
    if (done != size) {
        char* rest = (char*)file->buffer + done;
        int count = size - done;
        memcpy(rest, lbl_803D48C0, count);
        DCStoreRange(rest, count);
    }
    // restSize is 0 here.
    file->busy = restSize;
    gFileError = restSize;
    file->error = restSize;
}

// out = root + directory + path, with slashes instead of backslashes.
void Path__Join(const char* path, char* out, const char* directory, const char* root) {
    strcpy(out, root);
    strcat(out, directory);
    strcat(out, path);
    for (char* p = out; *p; p++) {
        if (*p == '\\') *p = '/';
    }
}

// FileError for a state of the drive (DVD_STATE_...); `other` for states that are not listed.
int DVD__MapStatusToFileError(int status, int other) {
    switch (status) {
    case -1: other = kFileFatal; break;
    case 0:                         // end
    case 1:                         // busy
    case 2:                         // waiting
    case 7:                         // motor stopped
    case 9:                         // ignored
    case 10: other = kFileOk; break;    // canceled
    case 4: other = kFileNoDisk; break;
    case 5: other = kFileCoverOpen; break;
    case 6: other = kFileWrongDisk; break;
    case 11: other = kFileRetry; break;
    }
    return other;
}

// Returns 1 when the operation is finished. Otherwise stores the state of the drive as the error and the bytes read so far.
int DvdFile__PollStatus(DvdFile* file, S32* outTransferred) {
    int error;
    switch (file->operation) {
    case kDvdSeek: error = kFileBadOffset; break;
    case kDvdWrite: error = kFileWriteFailed; break;
    case kDvdRead: error = kFileReadFailed; break;
    }
    if (file->busy == 0) {
        file->pos = file->pos + file->readSize;
        return 1;
    }
    int status = DVDGetDriveStatus();
    if ((status == 1 || status == 2) && outTransferred) *outTransferred = DVDGetTransferredSize(file->info);
    int result = DVD__MapStatusToFileError(status, error);
    gFileError = result;
    file->error = result;
    return 0;
}

// Stores the name of the game.
void App__SetTitle(const char* name) { strcpy(lbl_803A6A60, name); }

// Path of a data file on the disc. Without gUseGcnDataDir the name is used as it is.
void File__BuildPath(const char* name, char* out, int platformData) {
    if (!gUseGcnDataDir) {
        strcpy(out, name);
    } else {
        const char* directory;
        if (platformData) directory = "DATA_GCN\\";
        else directory = "DATA\\";
        Path__Join(name, out, directory, lbl_803A6960);
    }
}

// Returns 1 when no operation is pending any more, with its buffer, size and error. wait = 0: only looks once, and returns 0
// if the drive is still busy; any other value waits for the end. The outputs may be null.
int DvdFile__WaitForCompletion(DvdFile* file, int wait, GP(void)* outBuffer, S32* outSize, S32* outError) {
again:              // as a loop statement this compiles to other code
    if (file->operation == kDvdNone) {
        gFileError = kFileNothingPending;
        file->error = kFileNothingPending;
        if (outError) *outError = kFileNothingPending;
        return 1;
    }
    int busy = file->busy;
    if (busy == 0) {
        if (outBuffer) *outBuffer = file->buffer;
        if (outSize) *outSize = file->readSize;
        if (outError) *outError = file->error;
        file->operation = busy;
        return 1;
    }
    if (wait == 0) {
        if (DvdFile__PollStatus(file, outSize)) goto again;
        if (outError) *outError = file->error;
        return 0;
    }
    if (wait < 0) {
        while (!DvdFile__PollStatus(file, 0)) {}
        goto again;
    }
    // Reads the clock, but never gives up.
    Timer__GetMilliseconds();
    while (!DvdFile__PollStatus(file, 0)) Timer__GetMilliseconds();
    goto again;
}

// New file at the end of the list of open files.
DvdFile* DvdFile__Create() {
    DvdFile* file = DvdFile__New();
    if (!file) return 0;
    DvdFileList* list = &lbl_803D40B4;
    if (!list->head) {
        list->head = file;
        list->tail = file;
        file->next = 0;
        file->prev = 0;
    } else {
        file->next = 0;
        file->prev = list->tail;
        list->tail->next = file;
        list->tail = file;
    }
    list->count++;
    return file;
}

void DvdFile__Destroy(DvdFile* file) {
    if (file) {
        DvdFileList* list = &lbl_803D40B4;
        if (list->head == file) list->head = file->next;
        else file->prev->next = file->next;
        if (list->tail == file) list->tail = file->prev;
        else file->next->prev = file->prev;
        file->prev = 0;
        file->next = 0;
        list->count--;
        delete file;
    }
}
}
