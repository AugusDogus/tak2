#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern S32 lbl_804056A8;                 // archive mounted
extern S32 lbl_804056A4;
extern char lbl_8037A548[], lbl_8037A56C[], lbl_8037A58C[], lbl_8037A5AC[];
int fn_801C6878(const char*);
void fn_801C461C(char*, const char*, char*);   // build path
char* fn_801BF5C4(const char*, int, int);    // open stream
int fn_801BF94C(char*);                  // stream size
int fn_801BFBC8(char*, void*, int);      // stream read
void fn_801BF510(char*, int);            // stream dtor
void fn_801C1AE4(char*, const char*, ...);   // warning
void fn_801C1B80(char*, const char*, ...);   // info
int fn_801C1F48(char*, const char*);     // run command text
}
static inline int Mounted() { return lbl_804056A8 != 0; }
// Run a command file (name, or the selected element's file when name is empty).
extern "C" int fn_801C21FC(char* o, const char* name)
{
    if (Mounted()) return fn_801C6878(name);
    char path[0x200];
    if (name[0]) fn_801C461C(o, name, path);
    else fn_801C461C(o, F(char*, o, 0x10), path);
    char* s = fn_801BF5C4(path, 0, 0);
    if (!s) {
        fn_801C1AE4(o, lbl_8037A548, path);
        return 0;
    }
    int n = fn_801BF94C(s);
    char* buf = new char[n + 1];
    if (!buf) {
        fn_801C1AE4(o, lbl_8037A56C, name);
        goto fail;
    }
    if (fn_801BFBC8(s, buf, n) != n) {
        fn_801C1AE4(o, lbl_8037A58C, name);
        delete[] buf;
    fail:
        fn_801BF510(s, 3);
        return 0;
    }
    buf[n] = 0;
    fn_801BF510(s, 3);
    fn_801C1B80(o, lbl_8037A5AC, path);
    {
        int save = F(int, o, 4);
        F(int, o, 4) = 1;
        lbl_804056A4 = 0;
        int r = fn_801C1F48(o, buf);
        F(int, o, 4) = save;
        delete[] buf;
        return r;
    }
}
