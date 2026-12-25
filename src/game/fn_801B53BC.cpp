#include "port/types.h"
extern "C" { int File_Read(int b, int c, int d); }
extern "C" int fn_801B53BC(int a, int b, int c, int d) { return File_Read(b, c, d); }
