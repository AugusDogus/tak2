#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80260044(void*, int);
extern char lbl_803821D0[];
}
extern "C" void fn_8026B7E0(char* self, int pa4) {
    F(void*, self, 0xb0) = lbl_803821D0;
    fn_80260044(self, pa4);
}
