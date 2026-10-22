#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80033C8C(char*);                // leave the current mode
void fn_80033B54(char*, int);           // record destructor
}
static inline bool IsPooled(char* r) {
    bool b = true;
    if (!(F(unsigned, r, 0x130) & 0x100)) b = false;
    return b;
}

// Free a command: pooled records are marked free (0x200), others deleted.
extern "C" void fn_8003AE78(char* p, char* c) {
    fn_80033C8C(c);
    if (IsPooled(c)) F(unsigned, c, 0x130) |= 0x200;
    else if (c) fn_80033B54(c, 3);
}
