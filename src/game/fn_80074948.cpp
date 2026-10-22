#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_800847B0(void*, int);
extern char lbl_8036E0B0[];
}
extern "C" void fn_80074948(char* self, int pa4) {
    F(void*, self, 0x48) = lbl_8036E0B0;
    fn_800847B0(self, pa4);
}
