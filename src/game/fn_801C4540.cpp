#include "port/types.h"
extern "C" {
extern char lbl_8037A918[];              // "\\"
int fn_80190E70(const char*);            // strlen
void fn_80190DEC(char*, const char*);    // strcpy
void fn_80190CB4(char*, const char*);    // strcat
void fn_801C43FC(char*);                 // strip trailing blanks
}
// Set a directory string (leading spaces skipped, trailing blanks stripped, ending in '\\').
extern "C" int fn_801C4540(void* o, const char* dir, GP(char)* out)
{
    if (*out) delete[] *out;
    *out = 0;
    if (!dir) return 1;
    while (*(unsigned char*)dir == ' ') dir++;
    if (!*(unsigned char*)dir) return 0;
    *out = new char[fn_80190E70(dir) + 2];
    if (!*out) return 0;
    fn_80190DEC(*out, dir);
    fn_801C43FC(*out);
    if ((*out)[fn_80190E70(*out) - 1] != '\\') fn_80190CB4(*out, lbl_8037A918);
    return 1;
}
