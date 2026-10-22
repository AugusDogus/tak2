#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_8034F4BC[];
void fn_80054720(void*, int);
void fn_80054934(void*);
void fn_8005496C(void*);
}

// Constructor.
extern "C" char* fn_80053F78(char* p) {
    F(int, p, 0x0) = 0;
    F(float, p, 0xc) = lbl_8034F4BC[0];
    F(float, p, 0x8) = lbl_8034F4BC[0];
    F(float, p, 0x4) = lbl_8034F4BC[0];
    F(int, p, 0x2c) = 0;
    fn_80054720(p, 0);
    fn_80054934(p + 0x200);
    fn_80054934(p + 0x20c);
    fn_80054934(p + 0x218);
    fn_8005496C(p);
    return p;
}
