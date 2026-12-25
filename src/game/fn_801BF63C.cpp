#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8037A23C[];
int File__Release(char*);                 // close
void* FileHandle__Open(const char*, S32*, int);   // open file
void* MemAlloc(int, int);             // aligned alloc
char* fn_801C02A8(const char*);          // in-memory file
void* fn_801C02F8(const char*);          // archived file
int Compress__GetUnpackedSize(void*);                  // archived size
int fn_801CF2D0(void*, void*);          // extract
void File__RemapPath(char*, const char*);
int strcasecmp(char*, const char*);
void* dblLoad(const char*, int, int);
void* dblFindSection(int, const char*, void*, S32*);
int fn_801B8FD4(void*);                  // file size
int FileHandle__Close(void*, int);            // close file
int FileHandle__Read(void*, void*, int, int); // read
int MemFree(void*);                 // free
}
// Stream open: mode 1 opens the file for writing (64 KB buffer); otherwise the data comes from an
// in-memory file, an archive, a loaded resource, or the whole file read into a buffer.
extern "C" int fn_801BF63C(char* s, const char* name, int mode)
{
    char path[128];
    int info;
    int len;
    File__Release(s);
    F(int, s, 0x14) = 0;
    F(int, s, 0) = 0;
    F(int, s, 0xc) = 0;
    F(int, s, 0x10) = 0;
    F(int, s, 4) = 1;
    if (mode == 1) {
        F(void*, s, 0x14) = FileHandle__Open(name, &info, 1);
        F(void*, s, 0x18) = MemAlloc(0x10000, 0x20);
        F(int, s, 0x1c) = 0;
        return F(void*, s, 0x14) != 0;
    }
    char* m = fn_801C02A8(name);
    if (m) {
        F(int, s, 0) = F(int, m, 0);
        F(int, s, 0xc) = F(int, m, 0xc);
        F(int, s, 4) = 0;
        F(int, s, 0x10) = 0;
        return 1;
    }
    void* a = fn_801C02F8(name);
    if (a) {
        F(int, s, 0xc) = Compress__GetUnpackedSize(a);
        F(void*, s, 0) = MemAlloc(F(int, s, 0xc), 0x20);
        fn_801CF2D0(a, F(void*, s, 0));
        F(int, s, 4) = 1;
        F(int, s, 0x10) = 0;
        return 1;
    }
    File__RemapPath(path, name);
    void* res = 0;
    if (strcasecmp(path, name)) res = dblLoad(path, 0, 0);
    if (!res) {
        void* f = FileHandle__Open(name, &info, 0);
        if (!f) return 0;
        len = fn_801B8FD4(f);
        if (len <= 0) {
            FileHandle__Close(f, 0);
            return 0;
        }
        F(void*, s, 0) = MemAlloc(len, 0x20);
        if (!F(void*, s, 0)) return 0;
        int n = FileHandle__Read(f, F(void*, s, 0), len, 0);
        FileHandle__Close(f, 0);
        if (!n) {
            MemFree(F(void*, s, 0));
            F(void*, s, 0) = 0;
            return 0;
        }
    } else {
        F(void*, s, 0) = dblFindSection(0x500, lbl_8037A23C, res, &len);
        F(int, s, 4) = 0;
    }
    F(int, s, 0x10) = 0;
    F(int, s, 0xc) = len;
    return 1;
}
