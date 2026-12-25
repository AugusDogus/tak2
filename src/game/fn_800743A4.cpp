#include "port/types.h"
extern "C" {
extern GP(char) lbl_8039AA8C[];
void SaveGame__SelectOrAddStorageFile(void*, const char*);
}
// Select name table entry k.
extern "C" void fn_800743A4(void* o, int k)
{
    SaveGame__SelectOrAddStorageFile(o, lbl_8039AA8C[k]);
}
