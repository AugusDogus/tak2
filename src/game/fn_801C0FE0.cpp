#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8037A2F8[];              // vtable
void fn_8026B020(char*);                 // base ctor
}
extern "C" char* fn_801C0FE0(char* o)
{
    fn_8026B020(o);
    F(int, o, 0x804) = 0;
    F(char*, o, 0x800) = lbl_8037A2F8;
    return o;
}
