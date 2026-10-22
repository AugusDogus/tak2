#include "port/types.h"
extern "C" void fn_80307698(int, int);   // static initialisation/destruction of the TU's globals
// Global constructor entry (_GLOBAL_$I): initialise, priority 0xffff.
extern "C" void fn_80309118(void)
{
    fn_80307698(1, 0xffff);
}
