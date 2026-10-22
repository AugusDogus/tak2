#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_8026B05C(void*, int);
extern char lbl_8037A2F8[];
}
extern "C" void fn_801C1024(char* self, int pa4) {
    F(void*, self, 0x800) = lbl_8037A2F8;
    fn_8026B05C(self, pa4);
}
