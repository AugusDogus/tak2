#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_8037B890[]; int EventListener__Construct(void*); }
extern "C" char* fn_801CDA94(char* p) {
    EventListener__Construct(p);
    F(void*, p, 0x18) = lbl_8037B890;
    F(int, p, 0x20) = 0;
    F(int, p, 0x1c) = 0;
    return p;
}
