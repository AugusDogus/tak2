#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80388D18[];              // vtable
char* CMenuItem_ctor(char*);                // base constructor
int fn_802D65E4(char*);                 // member constructor
void fn_802D6DF4(char*);
}
// Constructor.
extern "C" char* CTextItem_ctor(char* p)
{
    CMenuItem_ctor(p);
    F(char*, p, 0x198) = lbl_80388D18;
    fn_802D65E4(p + 0x1a0);
    fn_802D6DF4(p);
    F(int, p, 0x1d8) = 0;
    F(int, p, 0x1dc) = 0;
    F(int, p, 0x1e0) = 0;
    F(int, p, 0x1e4) = 0;
    F(int, p, 0x1e8) = 0;
    return p;
}
