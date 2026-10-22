#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; virtual void F(char*); };
extern "C" void fn_8012A27C(char* p) { PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3d8)->F(p + 0x538); }
