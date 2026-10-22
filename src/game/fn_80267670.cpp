#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80268434(void*, int);
extern char lbl_80382570[];
}
extern "C" void fn_80267670(char* self, int pa4) {
    F(void*, self, 0x54) = lbl_80382570;
    fn_80268434(self, pa4);
}
