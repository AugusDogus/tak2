#include "port/types.h"
extern "C" {
void fn_80238BCC(const char* path, char* out);
int DVDConvertPathToEntrynum(const char* path);
}
// Returns whether the path names an entry on the disc.
extern "C" int fn_80238C4C(const char* path)
{
    char buf[0x80];
    fn_80238BCC(path, buf);
    return DVDConvertPathToEntrynum(buf) != -1;
}
