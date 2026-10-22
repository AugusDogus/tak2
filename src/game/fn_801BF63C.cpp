#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8037A23C[];
void fn_801BF868(char*);                 // close
void* fn_801B8D10(const char*, S32*, int);   // open file
void* fn_801BA0CC(int, int);             // aligned alloc
char* fn_801C02A8(const char*);          // in-memory file
void* fn_801C02F8(const char*);          // archived file
int fn_801CF3A0(void*);                  // archived size
void fn_801CF2D0(void*, void*);          // extract
void fn_801BFD08(char*, const char*);
int fn_80190C20(char*, const char*);
void* fn_80273AA0(const char*, int, int);
void* fn_80274F60(int, const char*, void*, S32*);
int fn_801B8FD4(void*);                  // file size
void fn_801B91B0(void*, int);            // close file
int fn_801B9050(void*, void*, int, int); // read
void fn_801BAC74(void*);                 // free
}
// Stream open: mode 1 opens the file for writing (64 KB buffer); otherwise the data comes from an
// in-memory file, an archive, a loaded resource, or the whole file read into a buffer.
extern "C" int fn_801BF63C(char* s, const char* name, int mode)
{
    char path[128];
    int info;
    int len;
    fn_801BF868(s);
    F(int, s, 0x14) = 0;
    F(int, s, 0) = 0;
    F(int, s, 0xc) = 0;
    F(int, s, 0x10) = 0;
    F(int, s, 4) = 1;
    if (mode == 1) {
        F(void*, s, 0x14) = fn_801B8D10(name, &info, 1);
        F(void*, s, 0x18) = fn_801BA0CC(0x10000, 0x20);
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
        F(int, s, 0xc) = fn_801CF3A0(a);
        F(void*, s, 0) = fn_801BA0CC(F(int, s, 0xc), 0x20);
        fn_801CF2D0(a, F(void*, s, 0));
        F(int, s, 4) = 1;
        F(int, s, 0x10) = 0;
        return 1;
    }
    fn_801BFD08(path, name);
    void* res = 0;
    if (fn_80190C20(path, name)) res = fn_80273AA0(path, 0, 0);
    if (!res) {
        void* f = fn_801B8D10(name, &info, 0);
        if (!f) return 0;
        len = fn_801B8FD4(f);
        if (len <= 0) {
            fn_801B91B0(f, 0);
            return 0;
        }
        F(void*, s, 0) = fn_801BA0CC(len, 0x20);
        if (!F(void*, s, 0)) return 0;
        int n = fn_801B9050(f, F(void*, s, 0), len, 0);
        fn_801B91B0(f, 0);
        if (!n) {
            fn_801BAC74(F(void*, s, 0));
            F(void*, s, 0) = 0;
            return 0;
        }
    } else {
        F(void*, s, 0) = fn_80274F60(0x500, lbl_8037A23C, res, &len);
        F(int, s, 4) = 0;
    }
    F(int, s, 0x10) = 0;
    F(int, s, 0xc) = len;
    return 1;
}
