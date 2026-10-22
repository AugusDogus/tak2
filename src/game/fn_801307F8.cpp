#include "port/types.h"
static inline bool On(char* q) { bool r = true; if (!PORT_F(S32, q, 0x1b8)) r = false; return r; }
extern "C" void fn_801307F8(char* p) { if (!On(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8))) PORT_F(GP(char), p, 0x63c) = p + 0x1fb8; }
