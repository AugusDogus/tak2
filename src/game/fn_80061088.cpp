#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D22FC(void*);

// Reset every widget of the HUD page and mark it closed.
extern "C" void fn_80061088(char* p)
{
    fn_802D22FC(p + 0x1c8);
    fn_802D22FC(p + 0x364);
    fn_802D22FC(p + 0x550);
    fn_802D22FC(p + 0x6ec);
    fn_802D22FC(p + 0x8d8);
    fn_802D22FC(p + 0xa74);
    fn_802D22FC(p + 0xc60);
    fn_802D22FC(p + 0xdfc);
    fn_802D22FC(p + 0xfe8);
    fn_802D22FC(p + 0x1184);
    fn_802D22FC(p + 0x1370);
    fn_802D22FC(p + 0x150c);
    fn_802D22FC(p + 0x16f8);
    fn_802D22FC(p + 0x18e4);
    fn_802D22FC(p + 0x1ad0);
    fn_802D22FC(p + 0x1cbc);
    fn_802D22FC(p + 0x1ea8);
    fn_802D22FC(p + 0x2044);
    fn_802D22FC(p + 0x2230);
    fn_802D22FC(p + 0x23cc);
    fn_802D22FC(p + 0x25b8);
    fn_802D22FC(p + 0x2754);
    int n = 4;
    {
        char* q = p + 0x2940;
        do {
            fn_802D22FC(q);
            q += 0x19c;
        } while (--n);
    }
    fn_802D22FC(p + 0x2fb0);
    fn_802D22FC(p + 0x314c);
    fn_802D22FC(p + 0x32e8);
    fn_802D22FC(p + 0x3484);
    fn_802D22FC(p + 0x3620);
    fn_802D22FC(p + 0x37bc);
    fn_802D22FC(p + 0x3958);
    fn_802D22FC(p + 0x3af4);
    fn_802D22FC(p + 0x3c90);
    fn_802D22FC(p + 0x3e88);
    fn_802D22FC(p + 0x4024);
    F(int, p, 0x19c) = n;
}
