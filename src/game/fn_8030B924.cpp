#include "port/types.h"
extern "C" void fn_8030B6A8(int, int);   // static initialisation/destruction of the TU's globals
// Global destructor entry (_GLOBAL_$D): destroy, priority 0xffff.
extern "C" void fn_8030B924(void)
{
    fn_8030B6A8(0, 0xffff);
}
