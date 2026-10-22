#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80370730[];             // vtable
extern char lbl_80370790[];             // member vtable
void fn_80043BDC(void*);                // member constructor
void fn_802D208C(void*);
void fn_802D6D08(void*);
}

// Front-end constructor: owner, id, the menu at +0xc and its sprite/text layers.
extern "C" char* fn_8003CA9C(char* p, int a, int b) {
    char* m = p + 0xc;
    F(int, p, 0x4) = a;
    F(int, p, 0x8) = b;
    F(char*, p, 0x0) = lbl_80370730;
    fn_80043BDC(m);
    F(char*, m, 0x198) = lbl_80370790;
    fn_802D208C(m + 0x46668);
    fn_802D6D08(m + 0x46804);
    return p;
}
