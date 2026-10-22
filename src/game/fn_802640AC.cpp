#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802647F4(void*, int);
extern char lbl_80382490[];
}
extern "C" void fn_802640AC(char* self, int pa4) {
    F(void*, self, 0x3c) = lbl_80382490;
    fn_802647F4(self, pa4);
}
