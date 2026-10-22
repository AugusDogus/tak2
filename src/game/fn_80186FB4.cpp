#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct T { virtual void v(); };
typedef void (T::*PMF)();
extern "C" void fn_80186FB4(char* f) { (F(T*, f, 0x4)->*F(PMF, f, 0x8))(); }
