#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80084B78(void*, int);
extern char lbl_8036A5D8[];
}
extern "C" void fn_801831A4(char* self, int pa4) {
    F(void*, self, 0x50) = lbl_8036A5D8;
    fn_80084B78(self, pa4);
}
