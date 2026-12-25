#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80378E18[];              // game object vtable
extern char* gInput;               // pads (+0x480)
extern char* gSound;               // (+0x4e0)
extern char* gGfx;               // (+0x700)
extern char* gConsole;               // variable manager
char* fn_801AC8A0(char*);                // base ctor
int fn_801AE734(char*);                 // pads ctor
int CSoundMgr_ctor(char*);
int CGfxMgr_ctor(char*);
void fn_801AC37C(char*);
char* CConsole_ctor(void*);                // variable manager ctor
}
// Game object ctor: base, members (+0x480 pads, +0x4e0, +0x700, +0x38c), their global pointers, and
// the variable manager (+0x6f8).
extern "C" char* CEngine_ctor(char* o)
{
    fn_801AC8A0(o);
    F(char*, o, 0x384) = lbl_80378E18;
    fn_801AE734(o + 0x480);
    CSoundMgr_ctor(o + 0x4e0);
    CGfxMgr_ctor(o + 0x700);
    fn_801AC37C(o + 0x38c);
    F(int, o, 0x388) = 0;
    gInput = o + 0x480;
    gSound = o + 0x4e0;
    gGfx = o + 0x700;
    char* m = CConsole_ctor(operator new(0x28));
    F(char*, o, 0x6f8) = m;
    gConsole = m;
    F(int, o, 0x6fc) = 0;
    F(int, o, 0x818) = 0;
    return o;
}
