#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern S32 lbl_804056A8;                 // archive mounted
int fn_801C67E0(const char*, S32*);
int fn_801C681C(void);
void fn_801C6834(void);
void CmdCon__BuildVarPath(char*, const char*, char*);   // build path
int fn_801BF550(const char*);            // resource available
}
static inline int Mounted() { return lbl_804056A8 != 0; }
// Is the named file (or the selected element's file when name is empty) available.
extern "C" int fn_801C2160(char* o, const char* name)
{
    if (Mounted()) {
        int h;
        if (!fn_801C67E0(name, &h)) return 0;
        int r = fn_801C681C();
        fn_801C6834();
        return r;
    }
    char path[0x200];
    if (name[0]) CmdCon__BuildVarPath(o, name, path);
    else CmdCon__BuildVarPath(o, F(char*, o, 0x10), path);
    return fn_801BF550(path);
}
