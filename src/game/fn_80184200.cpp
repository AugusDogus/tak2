#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_80367F00[], lbl_80367FA8[], lbl_80367E30[], CTeeter__vtable[]; void CFloater__dtor(void*, int); }
extern "C" void CTeeter__dtor(char* p, int pa4) {
    F(void*, p, 0x190) = lbl_80367F00;
    F(void*, p, 0x1ac) = lbl_80367FA8;
    F(void*, p, 0x4ac) = lbl_80367E30;
    F(void*, p, 0x30) = CTeeter__vtable;
    CFloater__dtor(p, pa4);
}
