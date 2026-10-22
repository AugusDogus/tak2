#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void* fn_80033B20(void*);               // record constructor (0x220 bytes)
void fn_80033C48(void*);                // allocate its buffer
}

// Script player constructor: clear the state and create the five command records.
extern "C" char* fn_8003AB84(char* p) {
    F(int, p, 0x0) = 0;
    F(int, p, 0x4) = 0;
    F(int, p, 0xc) = 0;
    F(int, p, 0x40) = 0;
    F(int, p, 0x44) = 0;
    F(int, p, 0x48) = 0;
    F(int, p, 0x5c) = 0;
    F(int, p, 0x50) = 0;
    F(int, p, 0x54) = 0;
    F(int, p, 0x4c) = 0;
    F(int, p, 0xa4) = 0;
    void** r = &F(void*, p, 0xfc);
    for (int i = 5; i; i--) {
        void* c = fn_80033B20(::operator new(0x220));
        *r++ = c;
        fn_80033C48(c);
    }
    return p;
}
