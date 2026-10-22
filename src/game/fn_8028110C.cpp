#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern S32 lbl_804056A0;
extern const float lbl_803838FC[], lbl_80383900[], lbl_80383904[], lbl_80383908[], lbl_8038390C[], lbl_80383910[], lbl_80383914[];
extern char lbl_8038382C[];
extern char lbl_80383840[];
extern char lbl_80383850[];
extern char lbl_80383864[];
extern char lbl_80383874[];
extern char lbl_8038388C[];
extern char lbl_803838A0[];
extern char lbl_803838B0[];
extern char lbl_803838C0[];
extern char lbl_803838D4[];
extern char lbl_803838DC[];
extern char lbl_803838EC[];
char* fn_80191044(void*, const void*, int);
void fn_80190DEC(char*, const char*);
void fn_80190CB4(char*, const char*);
void fn_801C1D78(int, char*);
void fn_801C211C(int, char*, char*);
void fn_801C28EC(int, char*, const char*, char*, int, int, int, int, int);
void fn_801C2AE0(int, char*, const char*, F32*, int, int, int, int, float);
void fn_801C3164(int, char*, const char*, F32*, int, int, int, int);
void fn_801C239C(int, char*);
}
extern "C" void fn_8028110C(char* o, const char* name1, const char* name2)
{
    char* nm = o + 0xc;
    fn_80191044(nm, name1, 9);
    F(float, o, 0x28) = lbl_80383900[0];
    F(float, o, 0x2c) = lbl_80383904[0];
    F(unsigned char, o, 0x1d) = 0x6f;
    F(unsigned char, o, 0x1e) = 0x4f;
    F(unsigned char, o, 0x1f) = 0x47;
    F(unsigned char, o, 0x20) = 7;
    F(unsigned char, o, 0x21) = 0;
    F(float, o, 0x24) = lbl_803838FC[0];
    F(unsigned char, o, 0x14) = 0;
    F(unsigned char, o, 0x1c) = 0x6f;
    F(float, o, 0x30) = lbl_80383908[0];
    F(float, o, 0x34) = lbl_8038390C[0];
    F(float, o, 0x38) = lbl_80383908[0];
    F(float, o, 0x3c) = lbl_80383910[0];
    F(float, o, 0x40) = lbl_80383908[0];
    F(float, o, 0x48) = lbl_80383908[0];
    F(float, o, 0x44) = lbl_80383914[0];
    char buf[0x100];
    char* p;
    if (name2 && *name2) {
        fn_80190DEC(buf, name2);
        p = nm;
        fn_80190CB4(buf, nm);
    } else {
        char* q = o + 0xc;
        fn_80190DEC(buf, q);
        p = q;
    }
    fn_801C1D78(lbl_804056A0, p);
    fn_801C211C(lbl_804056A0, p, buf);
    fn_801C28EC(lbl_804056A0, p, lbl_8038382C, (char*)o + 0x1c, 1, 0, 0, -1, 0);
    fn_801C28EC(lbl_804056A0, p, lbl_80383840, (char*)o + 0x1d, 1, 0, 0, -1, 0);
    fn_801C28EC(lbl_804056A0, p, lbl_80383850, (char*)o + 0x1e, 1, 0, 0, -1, 0);
    fn_801C28EC(lbl_804056A0, p, lbl_80383864, (char*)o + 0x1f, 1, 0, 0, -1, 0);
    fn_801C28EC(lbl_804056A0, p, lbl_80383874, (char*)o + 0x20, 1, 0, 0, -1, 0);
    fn_801C28EC(lbl_804056A0, p, lbl_8038388C, (char*)o + 0x21, 1, 0, 0, -1, 0);
    fn_801C2AE0(lbl_804056A0, p, lbl_803838A0, (F32*)(o + 0x24), 0, 0, -1, 0, lbl_80383900[0]);
    fn_801C2AE0(lbl_804056A0, p, lbl_803838B0, (F32*)(o + 0x28), 0, 0, -1, 0, lbl_80383900[0]);
    fn_801C2AE0(lbl_804056A0, p, lbl_803838C0, (F32*)(o + 0x2c), 0, 0, -1, 0, lbl_80383900[0]);
    fn_801C3164(lbl_804056A0, p, lbl_803838D4, (F32*)(o + 0x30), 0, 0, -1, 0);
    fn_801C2AE0(lbl_804056A0, p, lbl_803838DC, (F32*)(o + 0x3c), 0, 0, -1, 0, lbl_80383900[0]);
    fn_801C3164(lbl_804056A0, p, lbl_803838EC, (F32*)(o + 0x40), 0, 0, -1, 0);
    fn_801C239C(lbl_804056A0, p);
    fn_801C1D78(lbl_804056A0, p);
}
