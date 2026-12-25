#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80371AA8[];             // vtable
int fn_802CE2C4(void*);                // panel constructor
int CTextItem_ctor(void*);                // text constructor
int fn_802C898C(void*);
void CMenuItem_AddChild(void*, void*);         // attach child
}

// Extras page constructor: title text and two panels under the content node, plus a layer.
extern "C" char* fn_80043508(char* p) {
    fn_802CE2C4(p);
    char* title = p + 0xab0c;
    F(char*, p, 0x198) = lbl_80371AA8;
    char* a = p + 0xacf8;
    char* b = p + 0x15804;
    CTextItem_ctor(title);
    char* node = p + 0x1a0;
    fn_802CE2C4(a);
    fn_802CE2C4(b);
    char* layer = p + 0x20310;
    fn_802C898C(layer);
    CMenuItem_AddChild(node, title);
    CMenuItem_AddChild(node, a);
    CMenuItem_AddChild(node, b);
    CMenuItem_AddChild(p + 0x159a4, layer);
    return p;
}
