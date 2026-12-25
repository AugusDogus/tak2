#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80370760[];             // vtable
extern int lbl_803C64DC[];
int CTextItem_ctor(void*);                // member constructors
int CMenuItem_ctor(void*);
}

// Constructor (members at +0x18, +0x204, +0x3a0, three at +0x53c, +0xa10, +0xbac, +0xd48).
extern "C" char* fn_8003C2E8(char* p, int a, int b) {
    F(int, p, 0x4) = a;
    F(int, p, 0x8) = b;
    F(char*, p, 0x0) = lbl_80370760;
    CTextItem_ctor(p + 0x18);
    CMenuItem_ctor(p + 0x204);
    CMenuItem_ctor(p + 0x3a0);
    char* e = p + 0x53c;
    int i = 2;
    do {
        CMenuItem_ctor(e);
        e += 0x19c;
    } while (i-- != 0);
    CMenuItem_ctor(p + 0xa10);
    CMenuItem_ctor(p + 0xbac);
    CMenuItem_ctor(p + 0xd48);
    lbl_803C64DC[0] = 0;
    return p;
}
