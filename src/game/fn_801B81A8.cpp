#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void* fn_801B8B68(void*); void* fn_801B8BA0(void*);
int fn_801B92D8(void*, S32*, int);
char* fn_801B8390();
void fn_801B93A0(int); int fn_801B94C4(int); int fn_801B94D4(void*, int, int);
void* fn_801BA0CC(int, int); void fn_801B83D8(void*);
void fn_801B99AC(int, int, int, int, int);
}
extern "C" char* fn_801B81A8(void* name, int data, int flags) {
    int h;
    if (!fn_801B92D8(fn_801B8B68(name), &h, flags)) {
        if (!fn_801B92D8(fn_801B8BA0(name), &h, flags)) return 0;
    }
    char* e = fn_801B8390();
    if (!e) { fn_801B93A0(h); return 0; }
    int sz = fn_801B94C4(h);
    F(int, e, 0x14) = 0;
    F(int, e, 0x4) = sz;
    F(int, e, 0x8) = flags;
    if (!data) {
        F(int, e, 0) = 0x11;
        F(int, e, 0xc) = h;
        F(int, e, 0x10) = data;
    } else {
        F(int, e, 0) = 0x21;
        void* buf = fn_801BA0CC(sz, 8);
        F(void*, e, 0x10) = buf;
        if (!buf || !fn_801B94D4(buf, F(int, e, 0x4), h)) {
            fn_801B93A0(h);
            fn_801B83D8(e);
            return 0;
        }
        if (flags & 2) fn_801B99AC(h, -1, 0, 0, 0);
        fn_801B93A0(h);
    }
    return e;
}
