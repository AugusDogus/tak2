#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803D6E94[], lbl_803D6E88[];
void SList__Remove(void* l, void* p);
void SList__PushFront(void* l, void* p);
}
// Removes the node from the two lists and clears its flags.
extern "C" void fn_80287864(char* p)
{
    SList__Remove(lbl_803D6E94, p);
    SList__PushFront(lbl_803D6E88, p);
    PORT_F(U16, p, 2) = 0;
}
