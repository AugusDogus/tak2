#include "port/types.h"
struct E { char pad[0x4]; S32 v; char rest[0x1c - sizeof(int) - 0x4]; };
extern "C" E lbl_80376308[];
extern "C" int fn_8011A670(int i) { return lbl_80376308[i].v; }
