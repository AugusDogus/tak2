#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803730F8[];             // vtable
void fn_802D208C(void*);                // sprite constructor
void fn_802D6D08(void*);                // text constructor
void fn_802D2230(void*, void*);         // attach child
}

// Menu page constructor: background, text and four sprites, linked into a tree.
extern "C" char* fn_8003D670(char* p, int id) {
    char* text = p + 0x19c;
    fn_802D208C(p);
    char* a = p + 0x388;
    F(char*, p, 0x198) = lbl_803730F8;
    char* b = p + 0x524;
    char* c = p + 0x6c0;
    fn_802D6D08(text);
    char* d = p + 0x85c;
    fn_802D208C(a);
    fn_802D208C(b);
    fn_802D208C(c);
    fn_802D208C(d);
    F(int, p, 0x9f8) = id;
    fn_802D2230(c, d);
    fn_802D2230(d, a);
    fn_802D2230(a, text);
    fn_802D2230(p, b);
    fn_802D2230(p, c);
    return p;
}
