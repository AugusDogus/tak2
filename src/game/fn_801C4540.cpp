#include "port/types.h"
extern "C" {
extern char lbl_8037A918[];              // "\\"
int strlen(const char*);            // strlen
int strcpy(char*, const char*);    // strcpy
int strcat(char*, const char*);    // strcat
void String__TrimTrailingWhitespace(char*);                 // strip trailing blanks
}
// Set a directory string (leading spaces skipped, trailing blanks stripped, ending in '\\').
extern "C" int CmdCon__AssignDirectoryString(void* o, const char* dir, GP(char)* out)
{
    if (*out) delete[] *out;
    *out = 0;
    if (!dir) return 1;
    while (*(unsigned char*)dir == ' ') dir++;
    if (!*(unsigned char*)dir) return 0;
    *out = new char[strlen(dir) + 2];
    if (!*out) return 0;
    strcpy(*out, dir);
    String__TrimTrailingWhitespace(*out);
    if ((*out)[strlen(*out) - 1] != '\\') strcat(*out, lbl_8037A918);
    return 1;
}
