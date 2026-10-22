#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char lbl_8036E710[];
// Constructor: vtable at +0x48, id -1, no data.
extern "C" char* fn_8008478C(char* o)
{
    F(char*, o, 0x48) = lbl_8036E710;
    F(int, o, 0) = -1;
    F(int, o, 4) = 0;
    return o;
}
