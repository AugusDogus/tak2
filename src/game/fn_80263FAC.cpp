#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802647F4(void*, int);
extern char lbl_80382538[];
}
extern "C" void fn_80263FAC(char* self, int pa4) {
    F(void*, self, 0x3c) = lbl_80382538;
    fn_802647F4(self, pa4);
}
