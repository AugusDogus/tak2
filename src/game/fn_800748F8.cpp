#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8036E0B0[];
void fn_8008478C(char*);
}
// Constructor: base, vtable at +0x48, timer 0 and id -1 (owns its literal).
extern "C" char* fn_800748F8(char* o)
{
    fn_8008478C(o);
    F(char*, o, 0x48) = lbl_8036E0B0;
    F(float, o, 0x34) = 0.0f;
    F(int, o, 0x38) = -1;
    return o;
}
