#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_80368C50[], lbl_80368C30[], lbl_80368B60[], CDevice__vtable[]; void CFloater__dtor(void*, int); }
extern "C" void CDevice__dtor(char* p, int pa4) {
    F(void*, p, 0x190) = lbl_80368C50;
    F(void*, p, 0x1ac) = lbl_80368C30;
    F(void*, p, 0x4ac) = lbl_80368B60;
    F(void*, p, 0x30) = CDevice__vtable;
    CFloater__dtor(p, pa4);
}
