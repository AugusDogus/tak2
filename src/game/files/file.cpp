// File: a whole file in memory for reading, or a file written through a 64 KB buffer.
#define OWNS_801BD470
#include "game/functions.h"
#include "game/files.h"
#include "newlib/stdarg.h"

extern "C" {
char* __builtin_saveregs();         // with this type va_start copies in place, without a call of memcpy
void CopyBytes(void*, const void*, unsigned) asm("memcpy");
FileHandle* OpenHandle(const char* name, S32* error, int flags) asm("FileHandle__Open");
char* FindSection(int type, const char* name, DatabaseFile* database, S32* size) asm("dblFindSection");

File* File__FindRegistered(const char* name);
CompressedBlock* CompressedBlock__FindRegistered(const char* name);
int File__Register(File* file, const char* name);
int File__Open_801BF63C(File* file, const char* name, int mode, int);
int File__Release(File* file);
void File__Flush(File* file);
int File__Write(File* file, const char* data, int size);
void File__RemapPath(char* path, const char* name);

// Makes an empty file.
File* File__Construct(File* file) {
    file->data = 0;
    file->ownsData = 1;
    file->pos = 0;
    file->handle = 0;
    file->persistent = 0;
    file->writeBuffer = 0;
    file->writeCount = 0;
    return file;
}

// Bit 0 of `flags`: also frees the File itself.
void File__Close(File* file, int flags) {
    File__Release(file);
    if (flags & 1) Heap_Delete(file);
}

// Whether the file exists. If the name is replaced by File__RemapPath, this loads the database of that name.
int File__Exists_801BF550(const char* name) {
    char path[128];
    File__RemapPath(path, name);
    if (!strcasecmp(path, name)) return File__Exists_801B8BE8(name);
    return dblLoad(path, 0, 0) != 0;
}

// Opens a new File, 0 when that fails. The last parameter is not used.
File* File__Open_801BF5C4(const char* name, int mode, int unused) {
    File* file = File__Construct((File*)operator new(sizeof(File)));
    if (file && !File__Open_801BF63C(file, name, mode, unused)) {
        File__Close(file, 3);
        return 0;
    }
    return file;
}

// Opens `name` in an existing File. Reading looks for a registered file of that name, then for a registered packed block,
// then for the database that File__RemapPath gives, and then for the file itself.
int File__Open_801BF63C(File* file, const char* name, int mode, int) {
    char path[128];
    S32 error;
    S32 size;
    File__Release(file);
    file->handle = 0;
    file->data = 0;
    file->size = 0;
    file->pos = 0;
    file->ownsData = 1;
    if (mode == File::kWrite) {
        file->handle = OpenHandle(name, &error, kFileOpenLoose);
        file->writeBuffer = (char*)MemAlloc(File::kWriteBufferSize, 0x20);
        file->writeCount = 0;
        return file->handle != 0;
    }
    File* registered = File__FindRegistered(name);
    if (registered) {
        file->data = registered->data;
        file->size = registered->size;
        file->ownsData = 0;
        file->pos = 0;
        return 1;
    }
    CompressedBlock* packed = CompressedBlock__FindRegistered(name);
    if (packed) {
        file->size = Compress__GetUnpackedSize((char*)packed);
        file->data = (char*)MemAlloc(file->size, 0x20);
        Compress__UnpackBlock((char*)packed, file->data);
        file->ownsData = 1;
        file->pos = 0;
        return 1;
    }
    File__RemapPath(path, name);
    DatabaseFile* database = 0;
    if (strcasecmp(path, name)) database = (DatabaseFile*)dblLoad(path, 0, 0);
    if (!database) {
        FileHandle* handle = OpenHandle(name, &error, 0);
        if (!handle) return 0;
        size = FileHandle__GetSize((int*)handle);
        if (size <= 0) {
            FileHandle__Close(handle, 0);
            return 0;
        }
        file->data = (char*)MemAlloc(size, 0x20);
        if (!file->data) return 0;
        int ok = FileHandle__Read((int*)handle, file->data, size, 0);
        FileHandle__Close(handle, 0);
        if (!ok) {
            MemFree(file->data);
            file->data = 0;
            return 0;
        }
    } else {
        file->data = FindSection(kChunkFile, "1000", database, &size);
        file->ownsData = 0;
    }
    file->pos = 0;
    file->size = size;
    return 1;
}

// Writes what is left in the buffer, closes the file and frees its data. Returns nothing.
int File__Release(File* file) {
    File__Flush(file);
    if (file->writeBuffer) {
        MemFree(file->writeBuffer);
        file->writeBuffer = 0;
    }
    if (file->handle) {
        FileHandle__Close(file->handle, 0);
        file->handle = 0;
    }
    file->pos = 0;
    file->size = 0;
    if (file->ownsData && file->data) MemFree(file->data);
    file->data = 0;
}

void File__Flush(File* file) {
    if (file->writeBuffer) {
        if (file->writeCount) FileHandle__Write(file->handle, file->writeBuffer, file->writeCount, 0);
        file->writeCount = 0;
    }
}

int File__GetSize(File* file) { return file->size; }

// Moves the position; 0 when the new one is outside the file. From the current position only the end is checked.
int File__Seek(File* file, int offset, int whence) {
    File__Flush(file);
    switch (whence) {
    case File::kFromCurrent: {
        int pos = file->pos + offset;
        if (pos > file->size) return 0;
        file->pos = pos;
        break;
    }
    case File::kFromEnd: {
        int pos = file->size + offset;
        if (pos > file->size || pos < 0) return 0;
        file->pos = pos;
        break;
    }
    case File::kFromStart:
    default:
        if (offset < 0 || offset > file->size) return 0;
        file->pos = offset;
        break;
    }
    if (!file->data) FileHandle__Seek((int*)file->handle, file->pos);
    return 1;
}

// Only for a file opened for writing.
int File__Write(File* file, const char* data, int size) {
    if (file->data) return 0;
    int end = file->pos + size;
    file->pos = end;
    if (end > file->size) file->size = end;
    const char* src = data;
    while (size) {
        if (file->writeCount == File::kWriteBufferSize) {
            if (!FileHandle__Write(file->handle, file->writeBuffer, File::kWriteBufferSize, 0)) return 0;
            file->writeCount = 0;
        }
        int count = size;
        int room = File::kWriteBufferSize - file->writeCount;
        if (room < size) count = room;
        if (count > 0) {
            size -= count;
            memcpy(file->writeBuffer + file->writeCount, src, count);
            src += count;
            file->writeCount += count;
        }
    }
    return 1;
}

// Writes formatted text, which must not be longer than 1023 characters.
void File__Printf(File* file, const char* format, ...) {
    va_list args;
    va_start(args, format);
    char text[0x400];
    vsprintf(text, format, args);
    File__Write(file, text, strlen(text));
}

// Reads up to `size` bytes; the result is the number of bytes read.
int File__Read(File* file, void* out, int size) {
    if (!out || !file->data) return 0;
    int left = file->size - file->pos;
    if (!left) return 0;
    if (size > left) size = left;
    CopyBytes(out, file->data + file->pos, size);
    file->pos += size;
    return size;
}

// Reads a line with its '\n', at most size - 1 characters; 0 at the end of the file.
int File__ReadLine(File* file, char* out, int size) {
    if (!out || !file->data) return 0;
    int left = file->size - file->pos;
    if (!left) return 0;
    char* line = file->data + file->pos;
    size--;
    char* src = line;
    int count = 0;
    char* dst = out;
    while (count < size && count < left) {
        count++;
        *dst++ = *src++;
        if (dst[-1] == '\n') break;
    }
    memcpy(out, line, count);
    out[count] = 0;
    file->pos += count;
    return 1;
}

// Copies the name in lower case. From the first pattern of lbl_80405680 found in it on, the rest is replaced.
void File__RemapPath(char* path, const char* name) {
    PathRemap* remap = lbl_80405680;
    strcpy(path, name);
    strlwr(path);
    if (remap && remap->pattern) {
        do {
            char* match = strstr(path, remap->pattern);
            if (match) {
                *match = 0;
                strcat(path, remap->replacement);
                return;
            }
            remap++;
        } while (remap->pattern);
    }
}

// Registers a file under its name, so that later File__Open_801BF5C4 calls share its contents. They are `data` when it is not null
// (the File does not own them), else the file is read. A file that is registered already is returned as it is.
File* File__OpenRegistered(const char* name, char* data, int size) {
    File* registered = File__FindRegistered(name);
    if (registered) return registered;
    File* file;
    if (data) {
        file = File__Construct((File*)operator new(sizeof(File)));
        file->data = data;
        file->size = size;
        file->ownsData = 0;
        file->pos = 0;
    } else {
        file = File__Open_801BF5C4(name, File::kRead, 0);
    }
    if (!file) return 0;
    File__Register(file, name);
    return file;
}

// Closes the registered files; the persistent ones only when `all` is 1.
void File__DestroyAll(int all) {
    for (File* file = (File*)Database__FirstObject(kObjectFile); file; file = (File*)Database__NextObject()) {
        if (!file->persistent || all == 1) {
            Database__UnloadType(file);
            if (file) File__Close(file, 3);
        }
    }
}
}
