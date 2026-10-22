#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_8011D788(int);
}
extern "C" int fn_80149DAC(char* p) { return fn_8011D788(F(int, p, 0x0)); }
