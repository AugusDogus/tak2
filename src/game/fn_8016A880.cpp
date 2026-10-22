#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* fn_8023D758(int, int);
}
// Forwarder: the caller uses the result as an object (virtual call through it; PORT live failure 2026-10-07).
extern "C" char* fn_8016A880(char* p, int pa4) { return fn_8023D758(F(int, p, 0x0), pa4); }
