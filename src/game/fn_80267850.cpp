#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80268434(void*, int);
extern char lbl_803824C8[];
}
extern "C" void fn_80267850(char* self, int pa4) {
    F(void*, self, 0x54) = lbl_803824C8;
    fn_80268434(self, pa4);
}
