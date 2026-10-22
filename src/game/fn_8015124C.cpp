#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_803D5340[]; void fn_801CA6EC(char*, int, int, int, int); }
extern "C" void fn_8015124C(char* t, char* p) {
    if (!p) p = t + 0x80;
    if (p != F(char*, t, 0x4)) {
        F(char*, t, 0x4) = p;
        fn_801CA6EC(lbl_803D5340, 0x10010, 0, 0, 0);
    }
}
