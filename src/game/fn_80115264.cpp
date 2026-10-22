#include "port/types.h"
static inline bool On(U32 v) { bool r = true; if (!v) r = false; return r; }
extern "C" int fn_80115264(char* p) { U32 v = PORT_F(U32, PORT_F(GP(char), p, 0x5bf8), 0x1b8); int r = 0; if (On(v)) { switch (v) { case 0x18: case 0x19: case 0x1a: r = 1; } } else r = 1; return r; }
