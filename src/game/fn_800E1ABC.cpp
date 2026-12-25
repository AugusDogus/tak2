#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_80366E40[], lbl_80366E20[], lbl_80366D50[], lbl_80366EE8[]; void CFloater__dtor(void*, int); }
extern "C" void fn_800E1ABC(char* p, int pa4) {
    F(void*, p, 0x190) = lbl_80366E40;
    F(void*, p, 0x1ac) = lbl_80366E20;
    F(void*, p, 0x4ac) = lbl_80366D50;
    F(void*, p, 0x30) = lbl_80366EE8;
    CFloater__dtor(p, pa4);
}
