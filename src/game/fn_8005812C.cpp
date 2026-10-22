#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Page { char d[0x198]; virtual ~Page(); };

extern "C" void fn_8005812C(char* p) {
    F(int, p, 0x0) = 0;
    delete F(Page*, p, 0x14);
    F(Page*, p, 0x14) = 0;
}
