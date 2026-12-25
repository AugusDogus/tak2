#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void CMenuItem_dtor(void*, int);
extern char lbl_803870D8[];
}
extern "C" int fn_802C936C(char* self, int pa4) {
    F(void*, self, 0x198) = lbl_803870D8;
    CMenuItem_dtor(self, pa4);
}
