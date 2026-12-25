#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void Sphere__RemoveFromParent(void*);

// Reset every widget of the HUD page and mark it closed.
extern "C" void fn_80061088(char* p)
{
    Sphere__RemoveFromParent(p + 0x1c8);
    Sphere__RemoveFromParent(p + 0x364);
    Sphere__RemoveFromParent(p + 0x550);
    Sphere__RemoveFromParent(p + 0x6ec);
    Sphere__RemoveFromParent(p + 0x8d8);
    Sphere__RemoveFromParent(p + 0xa74);
    Sphere__RemoveFromParent(p + 0xc60);
    Sphere__RemoveFromParent(p + 0xdfc);
    Sphere__RemoveFromParent(p + 0xfe8);
    Sphere__RemoveFromParent(p + 0x1184);
    Sphere__RemoveFromParent(p + 0x1370);
    Sphere__RemoveFromParent(p + 0x150c);
    Sphere__RemoveFromParent(p + 0x16f8);
    Sphere__RemoveFromParent(p + 0x18e4);
    Sphere__RemoveFromParent(p + 0x1ad0);
    Sphere__RemoveFromParent(p + 0x1cbc);
    Sphere__RemoveFromParent(p + 0x1ea8);
    Sphere__RemoveFromParent(p + 0x2044);
    Sphere__RemoveFromParent(p + 0x2230);
    Sphere__RemoveFromParent(p + 0x23cc);
    Sphere__RemoveFromParent(p + 0x25b8);
    Sphere__RemoveFromParent(p + 0x2754);
    int n = 4;
    {
        char* q = p + 0x2940;
        do {
            Sphere__RemoveFromParent(q);
            q += 0x19c;
        } while (--n);
    }
    Sphere__RemoveFromParent(p + 0x2fb0);
    Sphere__RemoveFromParent(p + 0x314c);
    Sphere__RemoveFromParent(p + 0x32e8);
    Sphere__RemoveFromParent(p + 0x3484);
    Sphere__RemoveFromParent(p + 0x3620);
    Sphere__RemoveFromParent(p + 0x37bc);
    Sphere__RemoveFromParent(p + 0x3958);
    Sphere__RemoveFromParent(p + 0x3af4);
    Sphere__RemoveFromParent(p + 0x3c90);
    Sphere__RemoveFromParent(p + 0x3e88);
    Sphere__RemoveFromParent(p + 0x4024);
    F(int, p, 0x19c) = n;
}
