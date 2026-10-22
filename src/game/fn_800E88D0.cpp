#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_804056A0;            // settings/config registry
extern char lbl_80353B38[];              // 9-byte section name
extern F32 lbl_8035DF70[1];              // default value of the float settings
extern char lbl_8035DB4C[], lbl_8035DB50[], lbl_8035DB60[], lbl_8035DB78[], lbl_8035DB8C[], lbl_8035DBA8[], lbl_8035DBB8[], lbl_8035DBC8[], lbl_8035DBD4[], lbl_8035DBE8[], lbl_8035DBEC[], lbl_8035DBF4[], lbl_8035DC08[], lbl_8035DC1C[], lbl_8035DC30[], lbl_8035DC40[], lbl_8035DC50[], lbl_8035DC64[], lbl_8035DC7C[], lbl_8035DC94[], lbl_8035DCA0[], lbl_8035DCB4[], lbl_8035DCC8[], lbl_8035DCD8[], lbl_8035DCE8[], lbl_8035DCFC[], lbl_8035DD10[], lbl_8035DD24[], lbl_8035DD38[], lbl_8035DD4C[], lbl_8035DD64[], lbl_8035DD78[], lbl_8035DD8C[], lbl_8035DDA4[], lbl_8035DDBC[], lbl_8035DDC8[], lbl_8035DDE4[], lbl_8035DE00[], lbl_8035DE1C[], lbl_8035DE30[], lbl_8035DE40[], lbl_8035DE54[], lbl_8035DE68[], lbl_8035DE7C[], lbl_8035DE90[], lbl_8035DEA4[], lbl_8035DEB0[], lbl_8035DECC[], lbl_8035DEE8[], lbl_8035DF04[], lbl_8035DF10[], lbl_8035DF20[], lbl_8035DF2C[], lbl_8035DF3C[], lbl_8035DF4C[], lbl_8035DF5C[];
void fn_80190DEC(char*, const char*);    // strcpy
void fn_80190CB4(char*, const char*);    // strcat
int fn_801C1D78(char*, char*);
int fn_801C211C(char*, char*, char*);
int fn_801C2FA4(char*, char*, const char*, void*, int, int);
int fn_801C2AE0(char*, char*, const char*, F32*, int, int, int, int, float);
int fn_801C307C(char*, char*, const char*, void*, int, int, int, int);
int fn_801C3164(char*, char*, const char*, Vec3f*, int, int, int, int);
int fn_801C239C(char*, char*);
}
struct Sec9 { char c[9]; };
struct Name80 { char c[0x80]; };

// Reads the actor's tuning values from the settings file section "<prefix><section>" into the record p (floats/vectors at the
// offsets below, keyed by the setting names): first the section name is built (a2 given: a2 + the default suffix), the
// section is opened/registered, then every value is read in field order.
extern "C" void fn_800E88D0(char* p, char* a2) {
    PORT_TEMP(Sec9, sec9)(*(Sec9*)lbl_80353B38);   // section name and key buffer go to game code by address: guest memory on the host
    char* sec = (char*)&sec9;
    PORT_TEMP0(Name80, namew);
    char* name = namew.c;
    char* nm = name;
    if (a2 != 0 && a2[0] != 0) {
        fn_80190DEC(name, a2);
        fn_80190CB4(name, sec);
    } else {
        fn_80190DEC(name, sec);
    }
    fn_801C1D78(lbl_804056A0, sec);
    fn_801C211C(lbl_804056A0, sec, nm);
    fn_801C2FA4(lbl_804056A0, sec, lbl_8035DB4C, p, -1, 0);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DB50, (F32*)(p + 0x4), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DB60, (F32*)(p + 0x8), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DB78, (F32*)(p + 0xc), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DB8C, (F32*)(p + 0x10), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DBA8, (F32*)(p + 0x14), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DBB8, (F32*)(p + 0x18), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C307C(lbl_804056A0, sec, lbl_8035DBC8, p + 0x1c, 20, 0, -1, 0);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DBD4, (F32*)(p + 0x38), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C3164(lbl_804056A0, sec, lbl_8035DBE8, (Vec3f*)(p + 0x3c), 0, 0, -1, 0);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DBEC, (F32*)(p + 0x48), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DBF4, (F32*)(p + 0x4c), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DC08, (F32*)(p + 0x50), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DC1C, (F32*)(p + 0x54), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DC30, (F32*)(p + 0x58), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DC40, (F32*)(p + 0x5c), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DC50, (F32*)(p + 0x60), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DC64, (F32*)(p + 0x64), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DC7C, (F32*)(p + 0x68), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DC94, (F32*)(p + 0x6c), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DCA0, (F32*)(p + 0x70), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DCB4, (F32*)(p + 0x74), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DCC8, (F32*)(p + 0x78), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DCD8, (F32*)(p + 0x7c), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DCE8, (F32*)(p + 0x80), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DCFC, (F32*)(p + 0x84), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DD10, (F32*)(p + 0x88), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DD24, (F32*)(p + 0x8c), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DD38, (F32*)(p + 0x90), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DD4C, (F32*)(p + 0x94), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DD64, (F32*)(p + 0x98), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DD78, (F32*)(p + 0x9c), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DD8C, (F32*)(p + 0xa0), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DDA4, (F32*)(p + 0xa4), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C307C(lbl_804056A0, sec, lbl_8035DDBC, p + 0xa8, 20, 0, -1, 0);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DDC8, (F32*)(p + 0xc0), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DDE4, (F32*)(p + 0xc4), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DE00, (F32*)(p + 0xc8), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DE1C, (F32*)(p + 0xcc), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DE30, (F32*)(p + 0xd0), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DE40, (F32*)(p + 0xd4), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DE54, (F32*)(p + 0xd8), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DE68, (F32*)(p + 0xdc), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DE7C, (F32*)(p + 0xe0), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DE90, (F32*)(p + 0xe4), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C307C(lbl_804056A0, sec, lbl_8035DEA4, p + 0xe8, 20, 0, -1, 0);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DEB0, (F32*)(p + 0x100), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DECC, (F32*)(p + 0x104), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DEE8, (F32*)(p + 0x108), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C3164(lbl_804056A0, sec, lbl_8035DF04, (Vec3f*)(p + 0x10c), 0, 0, -1, 0);
    fn_801C307C(lbl_804056A0, sec, lbl_8035DF10, p + 0x118, 20, 0, -1, 0);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DF20, (F32*)(p + 0x12c), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DF2C, (F32*)(p + 0x130), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DF3C, (F32*)(p + 0x134), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DF4C, (F32*)(p + 0x138), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8035DF5C, (F32*)(p + 0x13c), 0, 0, -1, 0, lbl_8035DF70[0]);
    fn_801C239C(lbl_804056A0, sec);
}
