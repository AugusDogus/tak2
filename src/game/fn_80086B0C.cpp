#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803C5DFC[];
extern char lbl_80368C50[], lbl_80368C30[], lbl_80368B60[], CDevice__vtable[];
int fn_801E2090(char*, char*);
}
// Constructor: base with type id, four vtables, cleared links.
extern "C" char* CDevice__ctor(char* o)
{
    fn_801E2090(o, lbl_803C5DFC);
    F(char*, o, 0x190) = lbl_80368C50;
    F(char*, o, 0x1ac) = lbl_80368C30;
    F(char*, o, 0x4ac) = lbl_80368B60;
    F(char*, o, 0x30) = CDevice__vtable;
    F(int, o, 0x4f4) = 0;
    F(int, o, 0x564) = 0;
    return o;
}
