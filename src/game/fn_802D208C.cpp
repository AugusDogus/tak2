#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80389160[];              // base vtable
void fn_802D2690(char*);                 // init
}
// Base constructor: vtable, defaults, init.
extern "C" char* CMenuItem_ctor(char* p)
{
    F(char*, p, 0x198) = lbl_80389160;
    F(int, p, 0x194) = 1;
    F(int, p, 0x0) = 0;
    F(int, p, 0x4) = 0;
    F(int, p, 0x8) = 0;
    F(int, p, 0xc) = 0;
    F(int, p, 0x10) = 0;
    F(int, p, 0x14) = 0;
    F(int, p, 0x18) = 0;
    F(int, p, 0x1c) = 0;
    F(int, p, 0x20) = 0;
    F(int, p, 0x160) = 0;
    F(int, p, 0x164) = 0;
    F(int, p, 0x178) = 0;
    F(int, p, 0x17c) = 0;
    F(int, p, 0x180) = 0;
    F(int, p, 0x168) = 0;
    F(int, p, 0x16c) = 0;
    F(int, p, 0x170) = 0;
    F(int, p, 0x174) = 0;
    F(int, p, 0x188) = 0;
    F(int, p, 0x190) = 0;
    fn_802D2690(p);
    return p;
}
