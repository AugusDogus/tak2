#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8036EF50[];     // vtable
extern char* lbl_80404F60;      // list of these objects
int CMenuItem_ctor(void*);        // sprite ctor
int CTextItem_ctor(void*);        // text ctor
}
// Constructor: sprite base, a text, six sprites and four texts, then append to the global list.
extern "C" char* fn_8005F8B4(char* p)
{
    CMenuItem_ctor(p);
    F(char*, p, 0x198) = lbl_8036EF50;
    CTextItem_ctor(p + 0x19c);
    CMenuItem_ctor(p + 0x388);
    CMenuItem_ctor(p + 0x524);
    CMenuItem_ctor(p + 0x6c0);
    CMenuItem_ctor(p + 0x85c);
    CMenuItem_ctor(p + 0x9f8);
    CMenuItem_ctor(p + 0xb94);
    CTextItem_ctor(p + 0xd30);
    CTextItem_ctor(p + 0xf1c);
    CTextItem_ctor(p + 0x1108);
    CTextItem_ctor(p + 0x12f4);
    char* q = lbl_80404F60;
    F(char*, p, 0x14e0) = 0;
    if (!q) {
        lbl_80404F60 = p;
    } else {
        while (F(char*, q, 0x14e0)) q = F(char*, q, 0x14e0);
        F(char*, q, 0x14e0) = p;
    }
    F(int, p, 0x14e4) = 0;
    return p;
}
