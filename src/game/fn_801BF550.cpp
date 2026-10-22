#include "port/types.h"
extern "C" {
void fn_801BFD08(char*, const char*);
int fn_80190C20(char*, const char*);
int fn_801B8BE8(const char*);
void* fn_80273AA0(const char*, int, int);
}
// Is the named resource available: when its file name (fn_801BFD08) differs from the name the
// generic check fn_801B8BE8 decides, otherwise try loading it.
extern "C" int fn_801BF550(const char* name)
{
    char path[128];
    fn_801BFD08(path, name);
    if (!fn_80190C20(path, name)) return fn_801B8BE8(name);
    return fn_80273AA0(path, 0, 0) != 0;
}
