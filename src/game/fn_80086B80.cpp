#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_80368C50[], lbl_80368C30[], lbl_80368B60[], lbl_80368CF8[]; void fn_801E210C(void*, int); }
extern "C" void fn_80086B80(char* p, int pa4) {
    F(void*, p, 0x190) = lbl_80368C50;
    F(void*, p, 0x1ac) = lbl_80368C30;
    F(void*, p, 0x4ac) = lbl_80368B60;
    F(void*, p, 0x30) = lbl_80368CF8;
    fn_801E210C(p, pa4);
}
