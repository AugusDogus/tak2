#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802D2124(void*, int);
extern char lbl_803870D8[];
}
extern "C" void fn_802C936C(char* self, int pa4) {
    F(void*, self, 0x198) = lbl_803870D8;
    fn_802D2124(self, pa4);
}
