#include "port/types.h"
extern "C" void fn_801AE9FC(int, int);   // static initialisation/destruction of the TU's globals
// Global constructor entry (_GLOBAL_$I): initialise, priority 0xffff.
extern "C" void fn_801AEE5C(void)
{
    fn_801AE9FC(1, 0xffff);
}
