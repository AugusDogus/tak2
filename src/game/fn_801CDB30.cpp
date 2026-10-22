// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_804056A0;
extern const char lbl_8037B0A0[];   // "/"
int fn_80190E70(const char* s);              // strlen
char* fn_80190DEC(char* d, const char* s);   // strcpy
char* fn_80190CB4(char* d, const char* s);   // strcat
void fn_801C1D78(int g, int h);
void fn_801C211C(int g, int h, char* buf);
void fn_801C239C(int g, int h);
}
struct Snd {
    char pad[0x18];
    VS2(a) virtual void Changed();   // slot 2
};
// Set the sound's name (copied to a new buffer at +0x1c) and register it under "sub/name"; clears it when name is empty.
extern "C" void fn_801CDB30(Snd* o, const char* name, const char* sub)
{
    char buf[0x80];
    if (name && *name) {
        PORT_F(char*, o, 0x1c) = new char[fn_80190E70(name) + 1];
        fn_80190DEC(PORT_F(char*, o, 0x1c), name);
        if (sub && *sub) {
            fn_80190DEC(buf, sub);
            fn_80190CB4(buf, lbl_8037B0A0);
            fn_80190CB4(buf, PORT_F(char*, o, 0x1c));
        } else
            fn_80190DEC(buf, PORT_F(char*, o, 0x1c));
        int h = PORT_F(S32, o, 0x1c);
        fn_801C1D78(lbl_804056A0, h);
        fn_801C211C(lbl_804056A0, PORT_F(S32, o, 0x1c), buf);
    } else
        PORT_F(S32, o, 0x1c) = 0;
    o->Changed();
    if (PORT_F(S32, o, 0x1c)) {
        fn_801C239C(lbl_804056A0, PORT_F(S32, o, 0x1c));
        fn_801C1D78(lbl_804056A0, PORT_F(S32, o, 0x1c));
    }
}
