#include "port/types.h"
extern "C" {
int File__Release(int f);
void File_Close(int f, int flags);
}
// Close the file held at +0 (flush, then close) and clear it.
extern "C" void TableReader__Close(char* o)
{
    if (PORT_F(S32, o, 0)) {
        File__Release(PORT_F(S32, o, 0));
        if (PORT_F(S32, o, 0)) File_Close(PORT_F(S32, o, 0), 3);
        PORT_F(S32, o, 0) = 0;
    }
}
