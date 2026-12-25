#include "port/types.h"
extern "C" int Emitter__IsActive(char*);
extern "C" int Emitter__Deactivate(char*);
extern "C" int fn_800EA62C(char* p) { if (PORT_F(GP(char), p, 0x238) && Emitter__IsActive(PORT_F(GP(char), p, 0x238))) Emitter__Deactivate(PORT_F(GP(char), p, 0x238)); }
