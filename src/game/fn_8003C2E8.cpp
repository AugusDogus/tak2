#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80370760[];             // vtable
extern int lbl_803C64DC[];
void fn_802D6D08(void*);                // member constructors
void fn_802D208C(void*);
}

// Constructor (members at +0x18, +0x204, +0x3a0, three at +0x53c, +0xa10, +0xbac, +0xd48).
extern "C" char* fn_8003C2E8(char* p, int a, int b) {
    F(int, p, 0x4) = a;
    F(int, p, 0x8) = b;
    F(char*, p, 0x0) = lbl_80370760;
    fn_802D6D08(p + 0x18);
    fn_802D208C(p + 0x204);
    fn_802D208C(p + 0x3a0);
    char* e = p + 0x53c;
    int i = 2;
    do {
        fn_802D208C(e);
        e += 0x19c;
    } while (i-- != 0);
    fn_802D208C(p + 0xa10);
    fn_802D208C(p + 0xbac);
    fn_802D208C(p + 0xd48);
    lbl_803C64DC[0] = 0;
    return p;
}
