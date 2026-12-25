#include "port/types.h"
extern "C" {
void TableReader__Close(void* o);
int File_Open(int name, int a, int b);
}
// Open the file `name` into the reader (closing any previous one); true on success.
extern "C" int TableReader__Open(char* o, int name)
{
    TableReader__Close(o);
    PORT_F(S32, o, 0) = File_Open(name, 0, 1);
    return PORT_F(S32, o, 0) != 0;
}
