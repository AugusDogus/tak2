#include "port/types.h"
extern "C" {
void File__RemapPath(char*, const char*);
int strcasecmp(char*, const char*);
int fn_801B8BE8(const char*);
void* dblLoad(const char*, int, int);
}
// Is the named resource available: when its file name (File__RemapPath) differs from the name the
// generic check fn_801B8BE8 decides, otherwise try loading it.
extern "C" int fn_801BF550(const char* name)
{
    char path[128];
    File__RemapPath(path, name);
    if (!strcasecmp(path, name)) return fn_801B8BE8(name);
    return dblLoad(path, 0, 0) != 0;
}
