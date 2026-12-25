#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8037A91C[];              // default extension
int Path__HasDirectorySeparator(const char*);            // has a directory part
int strcpy(char*, const char*);    // strcpy
int strcat(char*, const char*);    // strcat
int strlen(const char*);            // strlen
void String__TrimTrailingWhitespace(char*);                 // strip trailing blanks
}
// File path for name: under the base directory (+0x24) unless it has its own directory part, with
// the default extension added when the last five characters have no '.'.
extern "C" void CmdCon__BuildVarPath(char* o, const char* name, char* out)
{
    if (Path__HasDirectorySeparator(name) || !F(char*, o, 0x24)) {
        strcpy(out, name);
    } else {
        strcpy(out, F(char*, o, 0x24));
        strcat(out, name);
    }
    String__TrimTrailingWhitespace(out);
    int i = strlen(out) - 5;
    if (i < 0) i = 0;
    for (char* p = out + i; *p; p++)
        if (*p == '.') return;
    strcat(out, lbl_8037A91C);
}
