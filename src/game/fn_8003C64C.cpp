#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802D2DE0(void*, int, int, int, int, int);   // create sprite layer
void fn_802D3750(void*, int, int, int, int, int);   // corner colour
void fn_802D3004(void*, float, float);
float fn_802D2388(void);                // screen width
float fn_802D23D4(void);                // screen height
void fn_802D3198(void*, float);
void fn_802D31A0(void*, float);
void fn_802D2A60(void*);
void fn_802D3DB4(void*);
}

// Title state 0: a full-screen black quad (layer +0x204) shown for 30 frames.
extern "C" void fn_8003C64C(char* p) {
    char* q = p + 0x204;
    F(int, p, 0xee4) = 0;
    fn_802D2DE0(q, F(int, p, 0xc), 0x12345678, 0, 1, 1);
    fn_802D3750(q, 0, 0, 0, 0, 0xff);
    fn_802D3750(q, 1, 0, 0, 0, 0xff);
    fn_802D3750(q, 2, 0, 0, 0, 0xff);
    fn_802D3750(q, 3, 0, 0, 0, 0xff);
    fn_802D3004(q, 0.0f, 0.0f);
    fn_802D3198(q, fn_802D2388());
    fn_802D31A0(q, fn_802D23D4());
    fn_802D2A60(q);
    fn_802D3DB4(q);
    F(float, p, 0xee8) = 30.0f;
}
