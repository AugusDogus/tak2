#include "port/types.h"
extern "C" void fn_801BA58C(void*, U32*, int, int);
extern "C" void fn_801BA518(void* h, U32* blk, unsigned size) {
    *blk = (size - 4) & 0x7ffffff;
    fn_801BA58C(h, blk, 0, 0);
}
