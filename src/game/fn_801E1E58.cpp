#include "port/types.h"
extern "C" int strlen(const char* s);   // strlen
// Returns the string at the cursor and advances past it (word aligned); 0 when the string is empty or the cursor null.
extern "C" char* Attr_ReadString(char* o)
{
    char* s = PORT_F(char*, o, 0);
    if (s) {
        if (!PORT_F(S32, s, 0)) {
            PORT_F(char*, o, 0) = s + 4;
            return 0;
        }
        int n = strlen(s);
        PORT_F(char*, o, 0) = PORT_F(char*, o, 0) + ((n + 4) & ~3);
        return s;
    }
    return 0;
}
