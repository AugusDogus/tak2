#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_801BBA44(void* p);   // operator delete[]
void fn_80266F74(int a, void* p);
}
// Frees the two arrays of the record and reinitialises it.
extern "C" void fn_80267030(int a, char* p)
{
    char* x = PORT_F(char*, p, 0);
    if (x) delete[] x;
    char* y = PORT_F(char*, p, 8);
    if (y) delete[] y;
    fn_80266F74(a, p);
}
