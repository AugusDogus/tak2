#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_8026E894(void*, int);
extern char lbl_80382E20[];
}
extern "C" void fn_8026E710(char* self, int pa4) {
    F(void*, self, 0x14) = lbl_80382E20;
    fn_8026E894(self, pa4);
}
