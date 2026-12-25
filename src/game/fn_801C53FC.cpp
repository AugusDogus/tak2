#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8037A928[];              // "on"
extern char lbl_8037A92C[];              // "off"
int strcpy(char*, const char*);    // strcpy
}
// Format a bool as "on"/"off".
extern "C" char* VarBool__GetAsString(char* v, char* buf)
{
    if (F(int, v, 0) & 2) return 0;
    strcpy(buf, *F(int*, v, 0x40) ? lbl_8037A928 : lbl_8037A92C);
    return buf;
}
