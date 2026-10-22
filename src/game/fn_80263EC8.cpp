#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_8025E378(void*, int);
extern char lbl_80382048[];
}
extern "C" void fn_80263EC8(char* self, int pa4) {
    F(void*, self, 0xc) = lbl_80382048;
    fn_8025E378(self, pa4);
}
