#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803C5E7C[];
extern char lbl_80368FD0[], lbl_80368FB0[], lbl_80368EE0[], CExploder__vtable[];
int fn_801E43F0(char*, char*);
}
// Constructor: base with type id, four vtables, cleared path/target state (owns its literals).
extern "C" char* CExploder__ctor(char* o)
{
    fn_801E43F0(o, lbl_803C5E7C);
    F(char*, o, 0x190) = lbl_80368FD0;
    F(char*, o, 0x1ac) = lbl_80368FB0;
    F(char*, o, 0x4ac) = lbl_80368EE0;
    F(char*, o, 0x30) = CExploder__vtable;
    F(int, o, 0x7ac) = 0;
    F(int, o, 0x7b0) = 1;
    F(int, o, 0x74c) = 0;
    F(int, o, 0x748) = 1;
    F(int, o, 0x6f8) = 0;
    F(int, o, 0x6fc) = 0;
    F(int, o, 0x700) = 0;
    F(int, o, 0x704) = 0;
    F(int, o, 0x708) = 0;
    F(int, o, 0x70c) = 0;
    F(int, o, 0x710) = 0;
    F(int, o, 0x714) = 0;
    F(int, o, 0x718) = 0;
    F(int, o, 0x71c) = 0;
    F(int, o, 0x720) = 0;
    F(int, o, 0x724) = 0;
    F(int, o, 0x728) = 0;
    F(int, o, 0x72c) = 0;
    F(int, o, 0x730) = 0;
    F(int, o, 0x734) = 0;
    F(int, o, 0x73c) = 0;
    F(int, o, 0x738) = 0;
    F(int, o, 0x754) = 0;
    F(int, o, 0x758) = 0;
    F(int, o, 0x760) = 0;
    F(int, o, 0x764) = 0;
    F(float, o, 0x788) = 0.0f;
    F(float, o, 0x78c) = 0.0f;
    F(float, o, 0x794) = 1.0f;
    F(int, o, 0x79c) = 0;
    F(float, o, 0x7a0) = 0.0f;
    F(int, o, 0x7a8) = 0;
    F(int, o, 0x7b4) = 0;
    F(float, o, 0x7a4) = 0.0f;
    F(int, o, 0x798) = 0;
    return o;
}
