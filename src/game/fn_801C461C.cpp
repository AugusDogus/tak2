#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8037A91C[];              // default extension
int fn_801C46E0(const char*);            // has a directory part
void fn_80190DEC(char*, const char*);    // strcpy
void fn_80190CB4(char*, const char*);    // strcat
int fn_80190E70(const char*);            // strlen
void fn_801C43FC(char*);                 // strip trailing blanks
}
// File path for name: under the base directory (+0x24) unless it has its own directory part, with
// the default extension added when the last five characters have no '.'.
extern "C" void fn_801C461C(char* o, const char* name, char* out)
{
    if (fn_801C46E0(name) || !F(char*, o, 0x24)) {
        fn_80190DEC(out, name);
    } else {
        fn_80190DEC(out, F(char*, o, 0x24));
        fn_80190CB4(out, name);
    }
    fn_801C43FC(out);
    int i = fn_80190E70(out) - 5;
    if (i < 0) i = 0;
    for (char* p = out + i; *p; p++)
        if (*p == '.') return;
    fn_80190CB4(out, lbl_8037A91C);
}
