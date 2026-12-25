#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8036FAE0[];   // vtable
void* fn_802D208C(void*);   // sprite ctor
void* fn_802D6D08(void*);   // text ctor
void fn_802D2230(void*, void*);
void fn_802D3E3C(void*);
}

// Constructor of a big HUD page: sprite base, its sprite/text members (a four-sprite row at
// +0x2940), every member registered as a child, then hidden.
extern "C" char* fn_80060B00(char* p)
{
    fn_802D208C(p);
    F(char*, p, 0x198) = lbl_8036FAE0;
    fn_802D208C(p + 0x1c8);
    fn_802D6D08(p + 0x364);
    fn_802D208C(p + 0x550);
    fn_802D6D08(p + 0x6ec);
    fn_802D208C(p + 0x8d8);
    fn_802D6D08(p + 0xa74);
    fn_802D208C(p + 0xc60);
    fn_802D6D08(p + 0xdfc);
    fn_802D208C(p + 0xfe8);
    fn_802D6D08(p + 0x1184);
    fn_802D208C(p + 0x1370);
    fn_802D6D08(p + 0x150c);
    fn_802D6D08(p + 0x16f8);
    fn_802D6D08(p + 0x18e4);
    fn_802D6D08(p + 0x1ad0);
    fn_802D6D08(p + 0x1cbc);
    fn_802D208C(p + 0x1ea8);
    fn_802D6D08(p + 0x2044);
    fn_802D208C(p + 0x2230);
    fn_802D6D08(p + 0x23cc);
    fn_802D208C(p + 0x25b8);
    fn_802D6D08(p + 0x2754);
    {
        char* q = p + 0x2940;
        int n = 3;
        do {
            fn_802D208C(q);
            q += 0x19c;
        } while (n-- != 0);
    }
    fn_802D208C(p + 0x2fb0);
    fn_802D208C(p + 0x314c);
    fn_802D208C(p + 0x32e8);
    fn_802D208C(p + 0x3484);
    fn_802D208C(p + 0x3620);
    fn_802D208C(p + 0x37bc);
    fn_802D208C(p + 0x3958);
    fn_802D208C(p + 0x3af4);
    fn_802D6D08(p + 0x3c90);
    fn_802D208C(p + 0x3e88);
    fn_802D6D08(p + 0x4024);
    fn_802D2230(p, p + 0x1c8);
    fn_802D2230(p, p + 0x364);
    fn_802D2230(p, p + 0x550);
    fn_802D2230(p, p + 0x6ec);
    fn_802D2230(p, p + 0x8d8);
    fn_802D2230(p, p + 0xa74);
    fn_802D2230(p, p + 0xc60);
    fn_802D2230(p, p + 0xdfc);
    fn_802D2230(p, p + 0xfe8);
    fn_802D2230(p, p + 0x1184);
    fn_802D2230(p, p + 0x1370);
    fn_802D2230(p, p + 0x150c);
    fn_802D2230(p, p + 0x16f8);
    fn_802D2230(p, p + 0x18e4);
    fn_802D2230(p, p + 0x1ad0);
    fn_802D2230(p, p + 0x1cbc);
    fn_802D2230(p, p + 0x1ea8);
    fn_802D2230(p, p + 0x2044);
    fn_802D2230(p, p + 0x2230);
    fn_802D2230(p, p + 0x23cc);
    fn_802D2230(p, p + 0x25b8);
    fn_802D2230(p, p + 0x2754);
    int n = 4;
    {
        char* q = p + 0x2940;
        do {
            fn_802D2230(p, q);
            q += 0x19c;
        } while (--n);
    }
    fn_802D2230(p, p + 0x2fb0);
    fn_802D2230(p, p + 0x314c);
    fn_802D2230(p, p + 0x32e8);
    fn_802D2230(p, p + 0x3484);
    fn_802D2230(p, p + 0x3620);
    fn_802D2230(p, p + 0x37bc);
    fn_802D2230(p, p + 0x3958);
    fn_802D2230(p, p + 0x3af4);
    fn_802D2230(p, p + 0x3c90);
    fn_802D2230(p, p + 0x3e88);
    fn_802D2230(p, p + 0x4024);
    F(int, p, 0x19c) = n;
    F(int, p, 0x4210) = n;
    fn_802D3E3C(p);
    return p;
}
