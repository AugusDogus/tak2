#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8003AE78(char*, char*);   // free a command

// Free all commands of the running script.
extern "C" void fn_8003AD7C(char* p) {
    if (F(char*, p, 0x5c)) {
        do {
            char* c = F(char*, p, 0x5c);
            char* next = F(char*, c, 0x4);
            fn_8003AE78(p, c);
            F(char*, p, 0x5c) = next;
        } while (F(char*, p, 0x5c));
    }
    F(char*, p, 0x5c) = 0;
}
