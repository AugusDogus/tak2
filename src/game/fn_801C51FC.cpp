#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8037AC68[];              // int variable vtable (second kind)
char* Variable__Init(char*, int, const char*, int, int);   // variable base ctor
}
// Integer variable ctor (second kind): unsigned and hex flags.
extern "C" char* fn_801C51FC(char* v, int flags, const char* name, int isUnsigned, int hex, int a, int b)
{
    Variable__Init(v, flags, name, a, b);
    F(int, v, 0x40) = isUnsigned;
    F(int, v, 0x44) = hex;
    F(char*, v, 4) = lbl_8037AC68;
    return v;
}
