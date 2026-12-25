// The packed file system: file streams on loose files or on files inside archives, and the lookup in the archives.
#define OWNS_801B76F4
#include "game/functions.h"
#include "game/files.h"

extern "C" {
extern const char _ctype_[];                       // character classes of the C library; bit 1: lower case
extern S32 lbl_804055F0;                            // only ever cleared, by FileStream__ShutdownPools
void* CopyBytes(void*, const void*, unsigned) asm("memcpy");
void Archive__SetDefaultSearchOrder(int searchOrder);
int FileStream__Seek(FileStream* stream, int offset, int whence);
int FileStream__Close(FileStream* stream);
void Archive__Close(Archive* archive);
FileStream* FileStream__OpenInternal(Archive* owner, const char* name, int load, int flags);
FileStream* FileStream__OpenLooseFile(const char* name, int load, int flags);
FileStream* FileStream__OpenArchiveEntry(Archive* archive, ArchiveEntry* entry, int load);
FileStream* FileStream__FindFreeSlot();
void FileStream__CloseSlot(FileStream* stream);
void FileStream__NormalizeArchivePath(const char* path, char* out);
ArchiveEntry* Archive__FindEntry(Archive* archive, const char* name);
int Archive__CloseBackingSource(Archive* archive);
char* File__GetGcnDataPath(const char* name);
char* File__GetDataPath(const char* name);

static inline int ToUpper(int c) { return (_ctype_ + 1)[(unsigned)c] & 2 ? c - 'a' + 'A' : c; }

int FileStream__InitializePools(int archives, int streams, int searchOrder) {
    int archiveBytes = archives * sizeof(Archive);
    lbl_804055E4 = archives;
    if (archiveBytes) {
        if (!(lbl_804055E0 = (Archive*)MemAlloc(archiveBytes, 8))) return 0;
        memset(lbl_804055E0, 0, archiveBytes);
    }
    int streamBytes = streams * sizeof(FileStream);
    lbl_804055EC = streams;
    if (!(lbl_804055E8 = (FileStream*)MemAlloc(streamBytes, 8))) return 0;
    memset(lbl_804055E8, 0, streamBytes);
    Archive__SetDefaultSearchOrder(searchOrder);
    return 1;
}

void FileStream__ShutdownPools() {
    if (lbl_804055E8) {
        for (int i = 0; i < lbl_804055EC; i++) FileStream__CloseSlot(&lbl_804055E8[i]);
        MemFree(lbl_804055E8);
        lbl_804055E8 = 0;
    }
    lbl_804055EC = 0;
    lbl_804055F0 = 0;
    if (lbl_804055E0) {
        for (int i = 0; i < lbl_804055E4; i++) Archive__Close(&lbl_804055E0[i]);
        MemFree(lbl_804055E0);
        lbl_804055E0 = 0;
    }
    lbl_804055E4 = 0;
    lbl_804055F4 = kArchiveOnly;
}

int Archive__GetPoolSize() { return lbl_804055E4; }

// Sets the search order of the archives that have none of their own.
void Archive__SetDefaultSearchOrder(int searchOrder) {
    if (searchOrder == kArchiveDefault) lbl_804055F4 = kArchiveOnly;
    else lbl_804055F4 = searchOrder;
}

// Whether the file can be opened.
int FileStream__Exists(Archive* owner, const char* name) {
    FileStream* stream = FileStream__OpenInternal(owner, name, 0, 0);
    if (!stream) return 0;
    FileStream__CloseSlot(stream);
    return 1;
}

FileStream* FileStream__Open(Archive* owner, const char* name, int load, int flags) {
    return FileStream__OpenInternal(owner, name, load, flags);
}

// Reads up to `size` bytes; the result is the number of bytes read, 0 after an error.
int FileStream__Read(void* out, int size, FileStream* stream) {
    if (!stream) return 0;
    S32 error;
    int count;
    if (stream->pos + size > stream->size) count = stream->size - stream->pos;
    else count = size;
    switch (stream->type) {
    case kStreamNested:
        FileStream__Seek(stream->stream, stream->offset + stream->pos, File::kFromStart);
        if (FileStream__Read(out, count, stream->stream) != count) return 0;
        break;
    case kStreamLoose:
        error = 0;
        if (!DvdFile__Seek(stream->dvd, stream->offset + stream->pos)) error = FileHandle__GetLastError();
        if (stream->flags & kFileOpenAsync) DvdFile__WaitForCompletion(stream->dvd, -1, 0, 0, (int)&error);
        if (error != 0) return 0;
        if (!DvdFile__Read(out, count, stream->dvd)) return 0;
        break;
    case kStreamArchive:
        DvdFile__Seek(stream->dvd, stream->offset + stream->pos);
        DvdFile__WaitForCompletion(stream->dvd, -1, 0, 0, (int)&error);
        if (error != 0) return 0;
        DvdFile__Read(out, count, stream->dvd);
        if (!(stream->flags & kFileOpenAsync)) {
            DvdFile__WaitForCompletion(stream->dvd, -1, 0, 0, (int)&error);
            if (error != 0) return 0;
        }
        break;
    case kStreamLooseInMemory:
    case kStreamArchiveInMemory:
    case kStreamNestedInMemory:
        CopyBytes(out, stream->data + stream->pos, count);
        break;
    }
    lbl_80405620 += count;
    stream->pos += count;
    return count;
}

// The result is whether the new position is valid. Only kFromEnd checks the lower limit of a relative position.
int FileStream__Seek(FileStream* stream, int offset, int whence) {
    if (!stream) return 0;
    switch (whence) {
    case File::kFromCurrent: {
        int pos = stream->pos + offset;
        if (pos > stream->size) return 0;
        stream->pos = pos;
        break;
    }
    case File::kFromEnd: {
        int pos = stream->size + offset;
        if (pos > stream->size) return 0;
        if (pos < 0) return 0;
        stream->pos = pos;
        break;
    }
    case File::kFromStart:
        if (offset < 0) return 0;
        if (offset > stream->size) return 0;
        stream->pos = offset;
        break;
    }
    return 1;
}

int FileStream__GetSize(FileStream* stream) {
    if (!stream) return -1;
    return stream->size;
}

int FileStream__Close(FileStream* stream) {
    if (!stream) return 0;
    FileStream__CloseSlot(stream);
    return 1;
}

// The file on the disc that the stream reads from; 0 if its data is in memory.
DvdFile* FileStream__GetUnderlyingHandle(FileStream* stream) {
    DvdFile* file;
    switch (stream->type) {
    case kStreamNested: file = FileStream__GetUnderlyingHandle(stream->stream); break;
    case kStreamLoose:
    case kStreamArchive: file = stream->dvd; break;
    case kStreamLooseInMemory:
    case kStreamArchiveInMemory:
    case kStreamNestedInMemory: file = 0; break;
    default: file = 0; break;
    }
    return file;
}

void Archive__Close(Archive* archive) {
    if (archive) {
        if (!archive->inMemory) {
            if (archive->entries) {
                MemFree(archive->entries);
                archive->entries = 0;
            }
        } else {
            if (archive->memory) MemFree(archive->memory);
            archive->memory = 0;
            archive->inMemory = 0;
            archive->entries = 0;
        }
        Archive__CloseBackingSource(archive);
    }
}

// Opens a file of one archive, or without an owner of any archive that is not hidden. The search order says whether a
// loose file on the disc is tried before, after or not at all.
FileStream* FileStream__OpenInternal(Archive* owner, const char* name, int load, int flags) {
    int ownerInMemory = 0;
    Archive* archive = owner;
    int searchOrder;
    char key[0x80];
    FileStream* stream;
    if (archive && archive->inMemory) ownerInMemory = 1;
    if (!archive || archive->searchOrder == kArchiveDefault) searchOrder = lbl_804055F4;
    else searchOrder = archive->searchOrder;
    if (ownerInMemory) searchOrder = kArchiveOnly;
    if (searchOrder == kArchiveLooseFirst) {
        FileStream* loose = FileStream__OpenLooseFile(name, load, flags);
        if (loose) return loose;
    }
    FileStream__NormalizeArchivePath(name, key);
    ArchiveEntry* entry;
    if (owner) {
        entry = Archive__FindEntry(owner, key);
    } else {
        entry = 0;
        for (int i = 0; i < lbl_804055E4 && !entry; i++) {
            archive = &lbl_804055E0[i];
            if (!(archive->flags & kArchiveHidden)) entry = Archive__FindEntry(archive, key);
        }
    }
    if (!entry) {
        if (searchOrder == kArchiveLooseLast) {
            FileStream* loose = FileStream__OpenLooseFile(name, load, flags);
            if (loose) return loose;
        }
        return 0;
    }
    stream = FileStream__OpenArchiveEntry(archive, entry, load);
    if (stream) {
        stream->flags = flags;
        FileHandle__LogOpenedFile(name);
    }
    return stream;
}

// Opens a file on the disc, under DATA_GCN or else under DATA. With `load` it is read into memory and closed again.
FileStream* FileStream__OpenLooseFile(const char* name, int load, int flags) {
    int dvd;
    if (!DvdFile__Open(File__GetGcnDataPath(name), &dvd, flags)) {
        if (!DvdFile__Open(File__GetDataPath(name), &dvd, flags)) return 0;
    }
    FileStream* stream = FileStream__FindFreeSlot();
    if (!stream) {
        DvdFile__Close(dvd);
        return 0;
    }
    int size = DvdFile__GetSize(dvd);
    stream->pos = 0;
    stream->size = size;
    stream->flags = flags;
    if (!load) {
        stream->type = kStreamLoose;
        stream->dvd = (DvdFile*)dvd;
        stream->offset = 0;
    } else {
        stream->type = kStreamLooseInMemory;
        char* data = (char*)MemAlloc(size, 8);
        stream->data = data;
        if (!data || !DvdFile__Read(data, stream->size, (void*)dvd)) {
            DvdFile__Close(dvd);
            FileStream__CloseSlot(stream);
            return 0;
        }
        if (flags & kFileOpenAsync) DvdFile__WaitForCompletion((void*)dvd, -1, 0, 0, 0);
        DvdFile__Close(dvd);
    }
    return stream;
}

// Opens an entry of an archive. `load` has no effect here.
FileStream* FileStream__OpenArchiveEntry(Archive* archive, ArchiveEntry* entry, int) {
    FileStream* stream = FileStream__FindFreeSlot();
    if (!stream) return 0;
    stream->size = entry->size;
    stream->pos = 0;
    if (archive->inMemory) {
        if (archive->flags & kArchiveNested) stream->type = kStreamNestedInMemory;
        else stream->type = kStreamArchiveInMemory;
        stream->file = 0;
        stream->offset = entry->offset;
    } else {
        if (archive->flags & kArchiveNested) {
            stream->type = kStreamNested;
            stream->stream = archive->stream;
        } else {
            stream->type = kStreamArchive;
            stream->dvd = archive->dvd;
        }
        stream->offset = entry->offset;
    }
    return stream;
}

FileStream* FileStream__FindFreeSlot() {
    for (int i = 0; i < lbl_804055EC; i++) {
        FileStream* stream = &lbl_804055E8[i];
        if (stream->type == kStreamFree) return stream;
    }
    return 0;
}

// Closes or frees only what belongs to the stream itself, not the file or memory of an archive.
void FileStream__CloseSlot(FileStream* stream) {
    switch (stream->type) {
    case kStreamFree: return;
    case kStreamLoose: DvdFile__Close((int)stream->dvd); break;
    case kStreamArchive:
    case kStreamNested: break;
    case kStreamLooseInMemory: MemFree(stream->data); break;
    }
    stream->type = kStreamFree;
}

// Turns a path into the form of ArchiveEntry::name: without a leading "./" or "/", with backslashes, in upper case.
void FileStream__NormalizeArchivePath(const char* path, char* out) {
    if (path[0] == '.' && (path[1] == '\\' || path[1] == '/')) path += 2;
    else if (path[0] == '\\' || path[0] == '/') path += 1;
    int length = strlen(path);
    int i;
    for (i = 0; i < length; i++) {
        char c = path[i];
        if (c == '/') out[i] = '\\';
        else out[i] = ToUpper(c);
    }
    out[i] = 0;
}

// Binary search in the entries, which are sorted by name.
ArchiveEntry* Archive__FindEntry(Archive* archive, const char* name) {
    int low = 0;
    int high = archive->entryCount - 1;
    while (low <= high) {
        int middle = (low + high) >> 1;
        int order = strcmp(name, archive->entries[middle].name);
        if (order == 0) return &archive->entries[middle];
        if (order < 0) high = middle - 1;
        else if (order > 0) low = middle + 1;
    }
    return 0;
}

int Archive__CloseBackingSource(Archive* archive) {
    if (archive->flags & kArchiveLoose) {
        if (archive->dvd) DvdFile__Close((int)archive->dvd);
        archive->dvd = 0;
    } else if (archive->flags & kArchiveNested) {
        FileStream__Close(archive->stream);
        archive->stream = 0;
    } else {
        archive->file = 0;
    }
    return 1;
}
}
