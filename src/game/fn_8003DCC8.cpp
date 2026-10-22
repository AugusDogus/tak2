#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80372148[];             // vtable
void fn_802D96B4(void*);                // base constructor
void fn_8003D73C(void*);                // list menu constructor
void fn_802C898C(void*);
void fn_8004A0D8(void*);
void fn_8004C8A4(void*);
}

// Main menu screen constructor.
extern "C" char* fn_8003DCC8(char* p) {
    fn_802D96B4(p);
    F(char*, p, 0x8) = lbl_80372148;
    fn_8003D73C(p + 0x10);
    fn_802C898C(p + 0x1b8);
    fn_8004A0D8(p + 0x4258);
    fn_8004C8A4(p + 0x1e440);
    F(int, p, 0xc) = 0;
    F(int, p, 0x344e0) = 1;
    return p;
}
