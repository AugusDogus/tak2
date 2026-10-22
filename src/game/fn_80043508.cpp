#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80371AA8[];             // vtable
void fn_802CE2C4(void*);                // panel constructor
void fn_802D6D08(void*);                // text constructor
void fn_802C898C(void*);
void fn_802D2230(void*, void*);         // attach child
}

// Extras page constructor: title text and two panels under the content node, plus a layer.
extern "C" char* fn_80043508(char* p) {
    fn_802CE2C4(p);
    char* title = p + 0xab0c;
    F(char*, p, 0x198) = lbl_80371AA8;
    char* a = p + 0xacf8;
    char* b = p + 0x15804;
    fn_802D6D08(title);
    char* node = p + 0x1a0;
    fn_802CE2C4(a);
    fn_802CE2C4(b);
    char* layer = p + 0x20310;
    fn_802C898C(layer);
    fn_802D2230(node, title);
    fn_802D2230(node, a);
    fn_802D2230(node, b);
    fn_802D2230(p + 0x159a4, layer);
    return p;
}
