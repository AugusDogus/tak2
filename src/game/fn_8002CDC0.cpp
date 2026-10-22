#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
void* fn_801BB8D8(int);                 // new

extern char* lbl_80390DDC[];          // script meters by slot
void fn_800641B4(void*, int);           // meter dtor
void fn_8006462C(char*);
}

// Script (value, slot): set the script meter's value (+0x2c) and redraw.
extern "C" void fn_8002CDC0(char* a, void* b) {
    float v = fn_802AB6B8(a, b);
    int s = fn_802AB650(a, b);
    if (lbl_80390DDC[s]) {
        F(float, lbl_80390DDC[s], 0x2c) = v;
        fn_8006462C(lbl_80390DDC[s]);
    }
}
