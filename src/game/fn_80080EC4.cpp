#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8036A5D8[];
int fn_8008495C(char*, void*);
char* ParticleEmitter_Create(int, char*, int, int, int, int, int, int, int);
int Emitter__Deactivate(char*);
}
// Constructor: base, vtable at +0x50, and the definition's model when flagged 0x800.
extern "C" char* fn_80080EC4(char* o, void* def)
{
    fn_8008495C(o, def);
    F(char*, o, 0x50) = lbl_8036A5D8;
    char* d = F(char*, o, 0);
    if (F(int, d, 0x98) && (F(unsigned, d, 0x40) & 0x800)) {
        F(char*, o, 0x38) = ParticleEmitter_Create(F(int, d, 0x98), F(char*, o, 0x30) + 0x40, 0, 0, 0, 0, 0, 0, -1);
        if (F(char*, o, 0x38)) Emitter__Deactivate(F(char*, o, 0x38));
    }
    return o;
}
