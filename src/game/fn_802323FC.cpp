// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* fn_80232684(void*, void*);
void fn_80232AB4(void*, void*);
int fn_8021E284(void*, void*, void*);
}
static inline void Release(char* x)
{
    char* c = F(char*, x, 0);
    if (c && F(int, x, 0xc)) {
        if (F(int, x, 0xc) == F(int, c, 0x18)) {
            int g = (F(int, x, 0xc) & 0x7fffffff) + 1;
            F(int, c, 0x18) = g;
            if (g < 0)
                F(int, c, 0x18) = 0;
        }
    }
}
extern "C" int fn_802323FC(char* o)
{
    char* x = o + 0x774;
    char* h = F(char*, o, 0x58);
    Release(x);
    F(char*, x, 0) = h;
    F(int, x, 0xc) = 0;
    int g2 = F(int, h, 0x18);
    if (g2 >= 0) {
        g2 = g2 | 0x80000000;
        F(int, h, 0x18) = g2;
        F(int, x, 0xc) = g2;
    } else
        F(int, x, 0xc) = 0;
    char* c2 = F(char*, x, 0);
    F(int, x, 4) = 0;
    if (F(int, x, 0xc) == F(int, c2, 0x18))
        F(int, c2, 0x14) = F(int, c2, 8);
    F(int, x, 0x14) = 0;
    F(int, x, 0x10) = 0;
    if (F(int, o, 0x6c) == 0 && F(int, x, 4) == 0) {
        do {
            char* n = fn_80232684(o, o + 0x30);
            if (!n) {
                F(int, o, 0x6c) = 1;
                return 0;
            }
            fn_80232AB4(o, n);
            char* p = n + 0x28;
            int k = fn_8021E284(p, o, o + 0xc);
            float st = F(float, o, 0x3c);
            switch (k) {
            case 0: F(float, o, 0x30) = F(float, o, 0x30) + st; break;
            case 1: F(float, o, 0x34) = F(float, o, 0x34) + st; break;
            case 2: F(float, o, 0x38) = F(float, o, 0x38) + st; break;
            case 3: F(float, o, 0x30) = F(float, o, 0x30) - st; break;
            case 4: F(float, o, 0x34) = F(float, o, 0x34) - st; break;
            case 5: F(float, o, 0x38) = F(float, o, 0x38) - st; break;
            }
            float dx = F(float, o, 0xc) - F(float, p, 0);
            float dy = F(float, o, 0x10) - F(float, p, 4);
            float dz = F(float, o, 0x14) - F(float, p, 8);
            float r = F(float, p, 0xc);
            int ok = 0;
            float ax = dx < 0 ? -dx : dx;
            float ay = dy < 0 ? -dy : dy;
            float az = dz < 0 ? -dz : dz;
            if (!(ax > r))
                if (!(ay > r))
                    ok = az <= r;
            F(int, o, 0x6c) = ok;
        } while (!F(int, o, 0x6c) && F(int, x, 4) == 0);
    }
    return F(int, x, 4);
}
