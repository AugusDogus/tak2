#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_8036B758[], lbl_8036B800[], lbl_8036B688[], lbl_8036B820[]; void CMover__dtor(void*, int); }
extern "C" void fn_80182984(char* p, int pa4) {
    F(void*, p, 0x190) = lbl_8036B758;
    F(void*, p, 0x1ac) = lbl_8036B800;
    F(void*, p, 0x4ac) = lbl_8036B688;
    F(void*, p, 0x30) = lbl_8036B820;
    CMover__dtor(p, pa4);
}
