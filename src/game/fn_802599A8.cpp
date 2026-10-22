#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_8023DE2C(void*, int);
extern char lbl_803811D0[];
}
extern "C" void fn_802599A8(char* self, int pa4) {
    F(void*, self, 0x8) = lbl_803811D0;
    fn_8023DE2C(self, pa4);
}
