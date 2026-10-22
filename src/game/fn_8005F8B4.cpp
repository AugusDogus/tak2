#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8036EF50[];     // vtable
extern char* lbl_80404F60;      // list of these objects
void fn_802D208C(void*);        // sprite ctor
void fn_802D6D08(void*);        // text ctor
}
// Constructor: sprite base, a text, six sprites and four texts, then append to the global list.
extern "C" char* fn_8005F8B4(char* p)
{
    fn_802D208C(p);
    F(char*, p, 0x198) = lbl_8036EF50;
    fn_802D6D08(p + 0x19c);
    fn_802D208C(p + 0x388);
    fn_802D208C(p + 0x524);
    fn_802D208C(p + 0x6c0);
    fn_802D208C(p + 0x85c);
    fn_802D208C(p + 0x9f8);
    fn_802D208C(p + 0xb94);
    fn_802D6D08(p + 0xd30);
    fn_802D6D08(p + 0xf1c);
    fn_802D6D08(p + 0x1108);
    fn_802D6D08(p + 0x12f4);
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
