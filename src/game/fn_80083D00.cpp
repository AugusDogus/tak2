#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8036A650[];
extern char CWeapon__vtable[];
int fn_801AEEB4(char*, void*);
void fn_80083D64(char*, int, int, int);
}
// Constructor: base with type id, both vtables, then default setup.
extern "C" char* fn_80083D00(char* o, void* type)
{
    fn_801AEEB4(o, type);
    F(char*, o, 0x190) = lbl_8036A650;
    F(char*, o, 0x30) = CWeapon__vtable;
    F(int, o, 0x24) = 0;
    fn_80083D64(o, 0, 0, 0);
    return o;
}
