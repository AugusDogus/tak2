#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void Heap_DeleteArray(void* p);   // operator delete[]
void fn_802809F4(void* o, int a);
}
// Reallocates the pointer table (n entries, cleared) and runs the post step.
extern "C" void MeshLOD__Initialize(char* o, int n, int a)
{
    char* t = PORT_F(char*, o, 8);
    if (t) delete[] t;
    if (n <= 0) {
        int z = 0;
        PORT_F(S32, o, 4) = z;
        PORT_F(S32, o, 8) = z;
    }
    PORT_F(S32, o, 4) = n;
    int* p = new int[n];
    int i = 0;
    PORT_F(int*, o, 8) = p;
    if (i < PORT_F(S32, o, 4)) {
        int z = 0;
        int off = 0;
        do {
            i++;
            char* e = (char*)off;
            e += (int)PORT_F(char*, o, 8);
            PORT_F(S32, e, 0) = z;
            off += 4;
        } while (i < PORT_F(S32, o, 4));
    }
    fn_802809F4(o, a);
}
