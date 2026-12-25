#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8036FAE0[];   // vtable
void* CMenuItem_ctor(void*);   // sprite ctor
void* CTextItem_ctor(void*);   // text ctor
void CMenuItem_AddChild(void*, void*);
void fn_802D3E3C(void*);
}

// Constructor of a big HUD page: sprite base, its sprite/text members (a four-sprite row at
// +0x2940), every member registered as a child, then hidden.
extern "C" char* fn_80060B00(char* p)
{
    CMenuItem_ctor(p);
    F(char*, p, 0x198) = lbl_8036FAE0;
    CMenuItem_ctor(p + 0x1c8);
    CTextItem_ctor(p + 0x364);
    CMenuItem_ctor(p + 0x550);
    CTextItem_ctor(p + 0x6ec);
    CMenuItem_ctor(p + 0x8d8);
    CTextItem_ctor(p + 0xa74);
    CMenuItem_ctor(p + 0xc60);
    CTextItem_ctor(p + 0xdfc);
    CMenuItem_ctor(p + 0xfe8);
    CTextItem_ctor(p + 0x1184);
    CMenuItem_ctor(p + 0x1370);
    CTextItem_ctor(p + 0x150c);
    CTextItem_ctor(p + 0x16f8);
    CTextItem_ctor(p + 0x18e4);
    CTextItem_ctor(p + 0x1ad0);
    CTextItem_ctor(p + 0x1cbc);
    CMenuItem_ctor(p + 0x1ea8);
    CTextItem_ctor(p + 0x2044);
    CMenuItem_ctor(p + 0x2230);
    CTextItem_ctor(p + 0x23cc);
    CMenuItem_ctor(p + 0x25b8);
    CTextItem_ctor(p + 0x2754);
    {
        char* q = p + 0x2940;
        int n = 3;
        do {
            CMenuItem_ctor(q);
            q += 0x19c;
        } while (n-- != 0);
    }
    CMenuItem_ctor(p + 0x2fb0);
    CMenuItem_ctor(p + 0x314c);
    CMenuItem_ctor(p + 0x32e8);
    CMenuItem_ctor(p + 0x3484);
    CMenuItem_ctor(p + 0x3620);
    CMenuItem_ctor(p + 0x37bc);
    CMenuItem_ctor(p + 0x3958);
    CMenuItem_ctor(p + 0x3af4);
    CTextItem_ctor(p + 0x3c90);
    CMenuItem_ctor(p + 0x3e88);
    CTextItem_ctor(p + 0x4024);
    CMenuItem_AddChild(p, p + 0x1c8);
    CMenuItem_AddChild(p, p + 0x364);
    CMenuItem_AddChild(p, p + 0x550);
    CMenuItem_AddChild(p, p + 0x6ec);
    CMenuItem_AddChild(p, p + 0x8d8);
    CMenuItem_AddChild(p, p + 0xa74);
    CMenuItem_AddChild(p, p + 0xc60);
    CMenuItem_AddChild(p, p + 0xdfc);
    CMenuItem_AddChild(p, p + 0xfe8);
    CMenuItem_AddChild(p, p + 0x1184);
    CMenuItem_AddChild(p, p + 0x1370);
    CMenuItem_AddChild(p, p + 0x150c);
    CMenuItem_AddChild(p, p + 0x16f8);
    CMenuItem_AddChild(p, p + 0x18e4);
    CMenuItem_AddChild(p, p + 0x1ad0);
    CMenuItem_AddChild(p, p + 0x1cbc);
    CMenuItem_AddChild(p, p + 0x1ea8);
    CMenuItem_AddChild(p, p + 0x2044);
    CMenuItem_AddChild(p, p + 0x2230);
    CMenuItem_AddChild(p, p + 0x23cc);
    CMenuItem_AddChild(p, p + 0x25b8);
    CMenuItem_AddChild(p, p + 0x2754);
    int n = 4;
    {
        char* q = p + 0x2940;
        do {
            CMenuItem_AddChild(p, q);
            q += 0x19c;
        } while (--n);
    }
    CMenuItem_AddChild(p, p + 0x2fb0);
    CMenuItem_AddChild(p, p + 0x314c);
    CMenuItem_AddChild(p, p + 0x32e8);
    CMenuItem_AddChild(p, p + 0x3484);
    CMenuItem_AddChild(p, p + 0x3620);
    CMenuItem_AddChild(p, p + 0x37bc);
    CMenuItem_AddChild(p, p + 0x3958);
    CMenuItem_AddChild(p, p + 0x3af4);
    CMenuItem_AddChild(p, p + 0x3c90);
    CMenuItem_AddChild(p, p + 0x3e88);
    CMenuItem_AddChild(p, p + 0x4024);
    F(int, p, 0x19c) = n;
    F(int, p, 0x4210) = n;
    fn_802D3E3C(p);
    return p;
}
