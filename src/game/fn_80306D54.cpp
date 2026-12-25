#include "port/types.h"
extern "C" int File_Read(int, int, int);
extern "C" int fn_80306D54(int a, int b, int c, int d) { return File_Read(b, c, d); }
