#include "port/types.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
int fn_802AFFB4(char* p);
void fn_802AB564(void* o, int ch, int v);
}
// Sets the channel to the result of fn_802AFFB4 for the table at +0x108 of the entry's data block.
extern "C" void fn_801DF684(char* o, int ch)
{
    char* e = fn_801D5FBC(o, ch, 0);
    fn_802AB564(o, ch, fn_802AFFB4(PORT_F(char*, e, 0x80) + 0x108));
}
