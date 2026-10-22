extern "C" void* __builtin_delete(void*);
extern "C" {
void fn_801FCD24(void* a, void* b, int save);
void fn_801E3FF8(void* o, void* b, int mode);
void fn_801F8B64(void* o);
int fn_802A5D44(int h);
void fn_801F98C4(void* o);
}
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801F9900(char* o, char* b, int save)
{
    int size = 0x74;
    if (save) {
        F(int, b, 0) = 0x12345678;
        F(float, b, 4) = F(float, o, 0x524);
        F(float, b, 8) = F(float, o, 0x528);
        F(float, b, 0xc) = F(float, o, 0x530);
        F(float, b, 0x10) = F(float, o, 0x534);
        F(int, b, 0x14) = F(int, o, 0x52c);
        F(int, b, 0x18) = F(int, o, 0x580);
        F(float, b, 0x20) = F(float, o, 0x590);
        for (int i = 0; i < 15; i++)
            F(int, b, 0x24 + i * 4) = F(int, o, 0x538 + i * 4);
        F(int, b, 0x60) = 0;
        unsigned fl = F(unsigned, b, 0x6c);
        fl = (fl & 0x7fffffff) | ((F(unsigned, o, 0x4f0) << 31));
        fl = (fl & ~0x40000000u) | ((F(unsigned, o, 0x4f4) << 30) & 0x40000000u);
        fl = (fl & ~0x10000000u) | ((F(unsigned, o, 0x4f8) << 28) & 0x10000000u);
        fl = (fl & ~0x08000000u) | ((F(unsigned, o, 0x4fc) << 27) & 0x08000000u);
        fl = (fl & ~0x04000000u) | ((F(unsigned, o, 0x500) << 26) & 0x04000000u);
        fl = (fl & ~0x02000000u) | ((F(unsigned, o, 0x504) << 25) & 0x02000000u);
        fl = (fl & ~0x01000000u) | ((F(unsigned, o, 0x508) << 24) & 0x01000000u);
        fl = (fl & ~0x00800000u) | ((F(unsigned, o, 0x50c) << 23) & 0x00800000u);
        int h1 = 0;
        if (F(char*, o, 0x57c)) h1 = F(int, F(char*, o, 0x57c), 0x108);
        F(int, b, 0x64) = h1;
        int h2 = 0;
        if (F(char*, o, 0x588)) h2 = F(int, F(char*, o, 0x588), 0x108);
        F(int, b, 0x68) = h2;
        fl = (fl & ~0x00400000u) | ((F(unsigned, o, 0x510) << 22) & 0x00400000u);
        F(unsigned, b, 0x6c) = fl;
        F(int, b, 0x70) = F(int, o, 0x5c8);
        if (F(char*, o, 0x584)) {
            F(unsigned, b, 0x6c) = fl | 0x20000000u;
            fn_801FCD24(F(char*, o, 0x584), b + 0x74, 1);
            size = 0x118;
        }
        size += ((size ^ 0xf) + 1) & 0xf;
        fn_801E3FF8(o, b + size, save);
    } else {
        F(float, o, 0x524) = F(float, b, 4);
        F(float, o, 0x528) = F(float, b, 8);
        F(float, o, 0x530) = F(float, b, 0xc);
        F(float, o, 0x534) = F(float, b, 0x10);
        F(int, o, 0x52c) = F(int, b, 0x14);
        F(int, o, 0x580) = F(int, b, 0x18);
        F(float, o, 0x590) = F(float, b, 0x20);
        for (int i = 0; i < 15; i++)
            F(int, o, 0x538 + i * 4) = F(int, b, 0x24 + i * 4);
        unsigned fl = F(unsigned, b, 0x6c);
        F(unsigned, o, 0x4f0) = fl >> 31;
        F(unsigned, o, 0x4f4) = (fl >> 30) & 1;
        F(unsigned, o, 0x4f8) = (fl >> 28) & 1;
        F(unsigned, o, 0x4fc) = (fl >> 27) & 1;
        F(unsigned, o, 0x500) = (fl >> 26) & 1;
        F(unsigned, o, 0x504) = (fl >> 25) & 1;
        F(unsigned, o, 0x508) = (fl >> 24) & 1;
        F(int, o, 0x57c) = 0;
        F(unsigned, o, 0x50c) = (fl >> 23) & 1;
        if (F(int, b, 0x64))
            F(int, o, 0x57c) = fn_802A5D44(F(int, b, 0x64));
        F(int, o, 0x588) = 0;
        if (F(int, b, 0x68))
            F(int, o, 0x588) = fn_802A5D44(F(int, b, 0x68));
        F(unsigned, o, 0x510) = (F(unsigned, b, 0x6c) >> 22) & 1;
        F(int, o, 0x5c8) = F(int, b, 0x70);
        unsigned has = (F(unsigned, b, 0x6c) >> 29) & 1;
        if (has) {
            char* sub = b + 0x74;
            if (F(int, o, 0x584) == 0)
                fn_801F8B64(o);
            fn_801FCD24(F(char*, o, 0x584), sub, 0);
            size = 0x118;
        } else {
            if (F(char*, o, 0x584))
                __builtin_delete(F(char*, o, 0x584));
            F(int, o, 0x584) = 0;
        }
        size += ((size ^ 0xf) + 1) & 0xf;
        fn_801E3FF8(o, b + size, save);
    }
    fn_801F98C4(o);
}
