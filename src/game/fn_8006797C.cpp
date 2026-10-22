#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802B3F2C(float);
char* fn_8029AC10(int);
char* fn_8029AC60(char*, int);
}
// Apply the fog value at +0x1c08 to every registered object that differs, flagging both dirty bits.
extern "C" void fn_8006797C(char* g)
{
    fn_802B3F2C(F(float, g, 0x1c08));
    char* o = fn_8029AC10(0);
    if (o) {
        int one = 1;
        do {
            char* e = o + 0xc;
            if (F(float, e, 8) != F(float, g, 0x1c08)) {
                F(float, e, 8) = F(float, g, 0x1c08);
                F(int, e, 0x88) = one;
                F(int, e, 0x68) = one;
            }
            o = fn_8029AC60(o, 0);
        } while (o);
    }
}
