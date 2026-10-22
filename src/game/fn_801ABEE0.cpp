#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80378E18[];              // game object vtable
extern char* lbl_804055C4;               // pads (+0x480)
extern char* lbl_80405788;               // (+0x4e0)
extern char* lbl_804055C0;               // (+0x700)
extern char* lbl_804056A0;               // variable manager
char* fn_801AC8A0(char*);                // base ctor
void fn_801AE734(char*);                 // pads ctor
void fn_8025A980(char*);
void fn_801ACCDC(char*);
void fn_801AC37C(char*);
char* fn_801C1794(void*);                // variable manager ctor
}
// Game object ctor: base, members (+0x480 pads, +0x4e0, +0x700, +0x38c), their global pointers, and
// the variable manager (+0x6f8).
extern "C" char* fn_801ABEE0(char* o)
{
    fn_801AC8A0(o);
    F(char*, o, 0x384) = lbl_80378E18;
    fn_801AE734(o + 0x480);
    fn_8025A980(o + 0x4e0);
    fn_801ACCDC(o + 0x700);
    fn_801AC37C(o + 0x38c);
    F(int, o, 0x388) = 0;
    lbl_804055C4 = o + 0x480;
    lbl_80405788 = o + 0x4e0;
    lbl_804055C0 = o + 0x700;
    char* m = fn_801C1794(operator new(0x28));
    F(char*, o, 0x6f8) = m;
    lbl_804056A0 = m;
    F(int, o, 0x6fc) = 0;
    F(int, o, 0x818) = 0;
    return o;
}
