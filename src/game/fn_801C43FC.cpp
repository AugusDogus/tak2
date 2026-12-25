#include "port/types.h"
extern "C" {
extern char lbl_8037A914[];              // trailing characters to strip
int strlen(const char*);            // strlen
int String__IsCharInSet(int, const char*);       // char in set
}
// Strip trailing blanks/line ends.
extern "C" void String__TrimTrailingWhitespace(char* s)
{
    int n = strlen(s);
    char* p = (char*)(n + (unsigned)s);
    while (n > 0 && String__IsCharInSet((signed char)p[-1], lbl_8037A914)) {
        *--p = 0;
        n--;
    }
}
