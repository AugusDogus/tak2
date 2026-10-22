#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char lbl_803D6D58[];
extern "C" void fn_802733A0(char* x) {
    char* b = lbl_803D6D58;
    if (F(char*, b, 0x3c) == x) F(char*, b, 0x3c) = F(char*, x, 0x0);
}
