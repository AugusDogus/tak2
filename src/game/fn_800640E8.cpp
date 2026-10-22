#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_80351A18[];
void fn_80064074(char*, int);
}
// Message-box timer: count down by dt and close the box when it runs out (unless help is up).
extern "C" void fn_800640E8(char* p, float dt)
{
    if (F(int, p, 0x3e7c) && !F(int, p, 0x3e80)) {
        float t = F(float, p, 0x3e84) - dt;
        F(float, p, 0x3e84) = t;
        if (!(t > lbl_80351A18[0])) fn_80064074(p, 1);
    }
}
