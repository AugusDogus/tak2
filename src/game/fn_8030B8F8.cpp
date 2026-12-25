#include "port/types.h"
extern "C" void fn_8030B6A8(int, int);   // static initialisation/destruction of the TU's globals
// Global constructor entry (_GLOBAL_$I): initialise, priority 0xffff.
extern "C" void fn_8030B8F8(void)
{
    fn_8030B6A8(1, 0xffff);
}
