#include "port/types.h"
extern "C" void fn_8011EBC8(char*);
extern "C" void fn_80157380(char*);
extern "C" void fn_8017B8B4(char*);
extern "C" void fn_801518D0(char* p) { fn_8011EBC8(p + 0x10); fn_80157380(p + 0x1bc); fn_8017B8B4(p + 0x4c4); }
