#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803730F8[];             // vtable
int CMenuItem_ctor(void*);                // sprite constructor
int CTextItem_ctor(void*);                // text constructor
void CMenuItem_AddChild(void*, void*);         // attach child
}

// Menu page constructor: background, text and four sprites, linked into a tree.
extern "C" char* fn_8003D670(char* p, int id) {
    char* text = p + 0x19c;
    CMenuItem_ctor(p);
    char* a = p + 0x388;
    F(char*, p, 0x198) = lbl_803730F8;
    char* b = p + 0x524;
    char* c = p + 0x6c0;
    CTextItem_ctor(text);
    char* d = p + 0x85c;
    CMenuItem_ctor(a);
    CMenuItem_ctor(b);
    CMenuItem_ctor(c);
    CMenuItem_ctor(d);
    F(int, p, 0x9f8) = id;
    CMenuItem_AddChild(c, d);
    CMenuItem_AddChild(d, a);
    CMenuItem_AddChild(a, text);
    CMenuItem_AddChild(p, b);
    CMenuItem_AddChild(p, c);
    return p;
}
