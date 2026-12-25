#include "port/types.h"
extern "C" {
int World__LoadEnv(char* o, const char* name);
}
// Forwarder: (reader, world name); the name is a string pointer (was declared int: a truncated pointer on the host; 2026-10-07).
extern "C" int fn_801E1C78(char* pa3, const char* pa4) { return World__LoadEnv(pa3, pa4); }
