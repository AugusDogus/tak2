#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803791E8[];              // base vtable
extern char* gGfxContext;
char* CGfxContext_ctor(void*);                // 0x74-byte object ctor
}
// Game object base ctor: vptr (+0x384), a 0x74-byte global object.
extern "C" char* fn_801AC8A0(char* o)
{
    F(int, o, 0) = 0;
    F(char*, o, 0x384) = lbl_803791E8;
    gGfxContext = CGfxContext_ctor(operator new(0x74));
    F(int, o, 8) = 0;
    return o;
}
