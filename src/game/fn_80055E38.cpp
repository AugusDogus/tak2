#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80273A2C(void);                 // begin loading
void fn_802739E4(int);                  // load flags
void fn_80273A54(void);                 // end loading
void* fn_80273AA0(const char*, int, int);   // find resource
int fn_8018E650(char*, const char*, ...);   // sprintf
extern char lbl_8034FF5C[];             // path format
extern GP(void) lbl_80405680;
extern char lbl_8039A52C[];
void* fn_801B8D84(const char*, S32*, S32*);   // open
int fn_801B914C(void*, int, int, int, void*);
void fn_801B91B0(void*, int);
void* fn_80273BEC(const char*, int, int, int, int, int);
}
struct Status { S32 a, b; };

// Read a level's data file in full, then register it (with its section table if it loaded).
extern "C" void* fn_80055E38(void*, const char* name) {
    char path[0x68];
    int size, x;
    Status st;
    fn_8018E650(path, lbl_8034FF5C, name);
    void* f = fn_801B8D84(path, &size, &x);
    while (fn_801B914C(f, 0, 0, 0, &st) != 1) {}
    fn_801B91B0(f, 0);
    fn_80273A2C();
    fn_802739E4(2);
    fn_802739E4(8);
    fn_802739E4(4);
    void* r = fn_80273BEC(path, size, x, 0, 0, 0);
    fn_80273A54();
    if (!r) {
        lbl_80405680 = r;
    } else {
        fn_802739E4(0x20);
        lbl_80405680 = lbl_8039A52C;
    }
    return r;
}
