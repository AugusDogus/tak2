#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_800847B0(void*, int);
extern char lbl_8036A618[];
}
extern "C" void fn_800805F0(char* self, int pa4) {
    F(void*, self, 0x48) = lbl_8036A618;
    fn_800847B0(self, pa4);
}
