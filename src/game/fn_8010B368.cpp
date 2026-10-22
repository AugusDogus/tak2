// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_8023B958=1,fn_802F702C=1,fn_8023B9D0=1,fn_80054FD4=0 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92110000,0x92110004=0x19,0x8040596C=0x92300000
// ppcdiff-run: PPC_RET=fn_80190C20=1,fn_8023B958=0,fn_802F702C=0xffffffff,fn_8023B9D0=0,fn_80054FD4=1 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92110000,0x92110004=0x19,0x8040596C=0x92300000
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_8023B958=1,fn_802F702C=1,fn_8023B9D0=1,fn_80054FD4=0 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92110000,0x92110004=0x15,0x8040596C=0x92300000
// ppcdiff-run: PPC_RET=fn_80190C20=1,fn_8023B958=0,fn_802F702C=0xffffffff,fn_8023B9D0=0,fn_80054FD4=1 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92110000,0x92110004=0x15,0x8040596C=0x92300000
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_8023B958=1,fn_802F702C=1,fn_8023B9D0=1,fn_80054FD4=0 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92110000,0x92110004=0xf,0x8040596C=0x92300000
// ppcdiff-run: PPC_RET=fn_80190C20=1,fn_8023B958=0,fn_802F702C=0xffffffff,fn_8023B9D0=0,fn_80054FD4=1 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92110000,0x92110004=0xf,0x8040596C=0x92300000
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_8023B958=1,fn_802F702C=1,fn_8023B9D0=1,fn_80054FD4=0 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92110000,0x92110004=0x8,0x8040596C=0x92300000
// ppcdiff-run: PPC_RET=fn_80190C20=1,fn_8023B958=0,fn_802F702C=0xffffffff,fn_8023B9D0=0,fn_80054FD4=1 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92110000,0x92110004=0x8,0x8040596C=0x92300000
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_8023B958=1,fn_802F702C=1,fn_8023B9D0=1,fn_80054FD4=0 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92110000,0x92110004=0x27,0x8040596C=0x92300000
// ppcdiff-run: PPC_RET=fn_80190C20=1,fn_8023B958=0,fn_802F702C=0xffffffff,fn_8023B9D0=0,fn_80054FD4=1 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92110000,0x92110004=0x27,0x8040596C=0x92300000
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_8023B958=1,fn_802F702C=1,fn_8023B9D0=1,fn_80054FD4=0 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92110000,0x92110004=0x25,0x8040596C=0x92300000
// ppcdiff-run: PPC_RET=fn_80190C20=1,fn_8023B958=0,fn_802F702C=0xffffffff,fn_8023B9D0=0,fn_80054FD4=1 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92110000,0x92110004=0x25,0x8040596C=0x92300000
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_8023B958=1,fn_802F702C=1,fn_8023B9D0=1,fn_80054FD4=0 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92110000,0x92110004=0x34,0x8040596C=0x92300000
// ppcdiff-run: PPC_RET=fn_80190C20=1,fn_8023B958=0,fn_802F702C=0xffffffff,fn_8023B9D0=0,fn_80054FD4=1 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92110000,0x92110004=0x34,0x8040596C=0x92300000
// ppcdiff-run: PPC_RET=fn_80190C20=0,fn_8023B958=1,fn_802F702C=1,fn_8023B9D0=1,fn_80054FD4=0 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92110000,0x92110004=0x2,0x8040596C=0x92300000
// ppcdiff-run: PPC_RET=fn_80190C20=1,fn_8023B958=0,fn_802F702C=0xffffffff,fn_8023B9D0=0,fn_80054FD4=1 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92110000,0x92110004=0x2,0x8040596C=0x92300000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_8034B96C[];
extern char lbl_8034EF58[];
extern char lbl_8034F32C[];
extern char lbl_80350034[];
extern char lbl_80350DE4[];
extern char lbl_80350EBC[];
extern char lbl_80351058[];
extern char lbl_80351EA8[];
extern char lbl_80354E38[];
extern char lbl_80354E68[];
extern char lbl_8035C058[];
extern char lbl_8035CD68[];
extern char lbl_8035D724[];
extern char lbl_8035F548[];
extern char lbl_8035F550[];
extern char lbl_8035F55C[];
extern char lbl_8035F56C[];
extern char lbl_8035F580[];
extern char lbl_8035F590[];
extern char lbl_8035F59C[];
extern char lbl_8035F5AC[];
extern char lbl_8035F5C0[];
extern char lbl_8035F5D8[];
extern char lbl_8035F5EC[];
extern char lbl_8035F5F8[];
extern char lbl_8035F614[];
extern char lbl_8035F628[];
extern char lbl_8035F63C[];
extern char lbl_8035F650[];
extern char lbl_8035F664[];
extern char lbl_8035F678[];
extern char lbl_8035F688[];
extern char lbl_8035F694[];
extern char lbl_8035F6A8[];
extern char lbl_8035F6B4[];
extern char lbl_8035F6BC[];
extern char lbl_8035F6D0[];
extern char lbl_8035F6DC[];
extern char lbl_8035F6E4[];
extern char lbl_8035F6EC[];
extern char lbl_8035F6F4[];
extern char lbl_8035F700[];
extern char lbl_8035F70C[];
extern char lbl_8035F718[];
extern char lbl_8035F720[];
extern char lbl_8035F728[];
extern const float lbl_8035F730[];
extern const float lbl_8035F734[];
extern const float lbl_8035F738[];
extern const float lbl_8035F73C[];
extern const float lbl_8035F740[];
extern const float lbl_8035F744[];
extern const float lbl_8035F748[];
extern const float lbl_8035F74C[];
extern const float lbl_8035F750[];
extern const float lbl_8035F754[];
extern const float lbl_8035F758[];
extern const float lbl_8035F75C[];
extern const float lbl_8035F760[];
extern const float lbl_8035F764[];
extern const float lbl_8035F768[];
extern const float lbl_8035F76C[];
extern char lbl_80399440[];
extern const float lbl_803D5280[];
extern char lbl_803D5340[];
extern char lbl_803D53E4[];
extern char* const lbl_80404EDC;
extern char* const lbl_80404F64;
extern char* const lbl_80405950;
extern char* const lbl_8040596C;
extern const unsigned lbl_80405BD0;
extern const unsigned lbl_80405BD4;
extern const unsigned lbl_80405BD8;
extern const unsigned lbl_80405BDC;
extern const unsigned lbl_80405BEC;
extern char* const lbl_804060DC;
void fn_80182D48();
void fn_80182D00();
void fn_80182D6C();
void fn_80182DD8();
void fn_80182DFC();
void fn_80182E20();
void fn_80182E44();
void fn_80182E68();
void fn_80182E8C();
void fn_80182ED4();
void fn_80182EB0();
void fn_80182D90();
void fn_80182DB4();
void fn_80182EF8();
void fn_80182F40();
void fn_80182F1C();
void fn_80182D24();
char* fn_802503A4(char*, int);
int fn_80190C20(const char*, const char*);
void fn_80190CB4(char*, const char*);
void fn_80190DEC(char*, const char*);   // out a1=4
void fn_8011501C(char*, void*, const char*, char*, int);
void fn_8011D9E4(char*, int);
void fn_8011A05C(char*);
int fn_80293088(const char*, char*, char*, int, int, int, int, int, int);
int fn_802F702C(char*, const char*);
char* fn_802F70E8(char*, int);
void fn_8025145C(char*, int);
void fn_80251500(char*, const char*);
void fn_80251C28(char*);
void fn_80251C44(char*, const char*, float*);   // in a3=3
void fn_80251DF4(char*, const char*, float*);   // in a3=3
void fn_8010F520(char*, int);
void fn_8011CACC(char*, char*, char*, char*);
void fn_8023B708(char*, char*, char*, int, char*, int);   // ign a5=0 a5=1 a5=2 a5=3
void fn_8011D124(char*);
void fn_8010F268(char*);
extern char lbl_8035F6C4[];
void fn_8011512C(char*, const char*, int, float);   // the original passes (self, lbl_8035F6C4, 0, now) as fn_801133F0 does
void fn_8010FA04(char*);
void fn_80115A54(char*, float);
void fn_8023C384(char*, int);
char* fn_8028AC10();
void fn_801CA53C(char*, char*, int);
void fn_802FC268(char*, char*);
int fn_8023B958(char*, const char*, char*);
void fn_8023BD50(char*, int, int);
void fn_8023BAB8(float*, char*, int);            // out a1=3
void fn_801CB128(char*, const char*);
char* fn_802EC188(char*, char*, const char*);
char* fn_802EC2C0(char*, int, int);
int fn_8023B9D0(char*, int);
char* fn_80286054(const char*, char*, int, float, float);
void fn_8028741C(char*, int);
void fn_8011A864(char*);
int fn_80054FD4(char*, const char*);
void fn_80051CB0(int, int);
void fn_80052554(int, char*);
void fn_8010C1D0(char*, int, int);
}
struct Sub { char pad[4]; virtual void Go(); };
struct Slf {
    char pad[0x30];
    VS8(a) VS8(b) VS1(c) virtual void Call17();
    VS8(d) VS8(e) VS3(f) virtual void Call37(int);
};
struct V3 { F32 x, y, z; };
#define COPY5(dst, src) do { F(unsigned, dst, 0) = F(unsigned, src, 0); F(char, dst, 4) = F(char, src, 4); } while (0)

// HUD/player controller constructor: sets the object flags, picks the base name (mode-dependent), registers the 17 handlers,
// builds the sub-objects (the 12-entry init list at +0x40c), identity transforms, reads the saved option bytes through
// fn_8023B958 and finally derives the "show" flag from the game mode.
extern "C" char* fn_8010B368(char* self, int a2, int p3, int p4, int p5, int p6, int p7, int p8, int p9) {
    char* ret = fn_802503A4(self, p4);
    char* o80 = F(char*, self, 0x80);
    F(unsigned, o80, 0xd0) = F(unsigned, lbl_8035F548, 0);
    F(unsigned short, o80, 0xd4) = F(unsigned short, lbl_8035F548, 4);
    F(char, o80, 0xd6) = F(char, lbl_8035F548, 6);
    unsigned fl = lbl_80405BD0 | lbl_80405BDC | lbl_80405BD8;
    F(unsigned, self, 0x10) = F(unsigned, self, 0x10) | fl;
    if (p5 != 0) F(unsigned, self, 0x10) = F(unsigned, self, 0x10) | lbl_80405BD4;
    F(unsigned, self, 0x14) = lbl_80405BEC;
    F(int, self, 0x330) = p6;
    F(int, self, 0x60fc) = p7;
    F(int, self, 0x5bdc) = 0;
    F(int, self, 0x5bc4) = p9;
    F(int, self, 0x5bcc) = 0;
    int mode = F(int, F(char*, lbl_80404F64, 0x3a0), 4);
    char nameBuf[16];
    char nameBuf2[16];
    if (mode > 0x18 && mode <= 0x1b) {
        F(unsigned, nameBuf, 0) = F(unsigned, lbl_8035F550, 0);
        F(unsigned, nameBuf, 4) = F(unsigned, lbl_8035F550, 4);
        F(char, nameBuf, 8) = F(char, lbl_8035F550, 8);
    } else {
        COPY5(nameBuf, lbl_8034EF58);
    }
    if (fn_80190C20(nameBuf, lbl_8034EF58) == 0) {
        COPY5(nameBuf2, lbl_8034EF58);
        fn_80190CB4(nameBuf2, lbl_8035D724);
    } else {
        nameBuf2[0] = 0;
    }
    F(char*, o80, 0x100) = self;
    fn_8011501C(self, (void*)fn_80182D48, lbl_8035F55C, self, 0);
    fn_8011501C(self, (void*)fn_80182D00, lbl_8035F56C, self, 0);
    fn_8011501C(self, (void*)fn_80182D6C, lbl_8035F580, self, 0);
    fn_8011501C(self, (void*)fn_80182DD8, lbl_8035F590, self, 0);
    fn_8011501C(self, (void*)fn_80182DFC, lbl_8035F59C, self, 0);
    fn_8011501C(self, (void*)fn_80182E20, lbl_8035F5AC, self, 0);
    fn_8011501C(self, (void*)fn_80182E44, lbl_8035F5C0, self, 0);
    fn_8011501C(self, (void*)fn_80182E68, lbl_8035F5D8, self, 0);
    fn_8011501C(self, (void*)fn_80182E8C, lbl_8035F5EC, self, 0);
    fn_8011501C(self, (void*)fn_80182ED4, lbl_8035F5F8, self, 0);
    fn_8011501C(self, (void*)fn_80182EB0, lbl_8035F614, self, 0);
    fn_8011501C(self, (void*)fn_80182D90, lbl_8035F628, self, 0);
    fn_8011501C(self, (void*)fn_80182DB4, lbl_8035F63C, self, 0);
    fn_8011501C(self, (void*)fn_80182EF8, lbl_8035F650, self, 0);
    fn_8011501C(self, (void*)fn_80182F40, lbl_8035F664, self, 0);
    fn_8011501C(self, (void*)fn_80182F1C, lbl_8035F678, self, 0);
    fn_8011501C(self, (void*)fn_80182D24, lbl_8035F688, self, 0);
    fn_8011D9E4(self + 0x5bfc, p8);
    fn_8011A05C(self + 0x5fe0);
    float zero = lbl_8035F730[0];
    F(float, self, 0x1d0) = zero; F(float, self, 0x1d8) = zero; F(float, self, 0x1d4) = zero; F(float, self, 0x1e4) = zero;
    F(int, self, 0x6360) = 0; F(int, self, 0x6344) = 0; F(int, self, 0x633c) = 0; F(int, self, 0x6340) = 0;
    char* pa = self + 0x34;
    char* pb = self + 0x64;
    int m = F(int, F(char*, lbl_80404F64, 0x3a0), 4);
    if (m >= 0x19 && m <= 0x1b) {
        F(int, self, 0x633c) = fn_80293088(lbl_8035F694, pa, pb, 0, 0, 0, 0, 0, -1);
        F(int, self, 0x6340) = fn_80293088(lbl_8035F6A8, pa, pb, 0, 0, 0, 0, 0, -1);
        char* g = lbl_8040596C;
        if (g) {
            int idx = fn_802F702C(g, lbl_80351EA8);
            if (idx >= 0) {
                char* ob = fn_802F70E8(lbl_8040596C, idx);
                F(char*, self, 0x6360) = ob;
                if (ob) F(float, ob, 0x24) = lbl_8035F734[0] * lbl_8035F738[0];
            }
        }
    } else if (m == 0x15 || m == 8 || m == 0x27) {
        fn_8025145C(self, 2);
        fn_80251500(self, lbl_8035F6B4);
        fn_80251500(self, lbl_8035CD68);
        fn_80251C28(self);
        ((Slf*)self)->Call37(1);
        PORT_TEMP0(V3, v);
        v.x = lbl_8035F73C[0]; v.y = lbl_8035F738[0]; v.z = lbl_8035F740[0];
        fn_80251C44(self, lbl_8035F6B4, &v.x);
        float f31 = lbl_8035F730[0];
        v.x = f31; v.y = lbl_8035F744[0]; v.z = f31;
        fn_80251DF4(self, lbl_8035F6B4, &v.x);
        v.x = lbl_8035F748[0]; v.y = lbl_8035F748[0]; v.z = lbl_8035F74C[0];
        fn_80251C44(self, lbl_8035CD68, &v.x);
        v.x = f31; v.y = f31; v.z = lbl_8035F750[0];
        fn_80251DF4(self, lbl_8035CD68, &v.x);
    } else if (m == 0xf) {
        F(int, self, 0x5ba4) = 0;
        F(int, self, 0x5ba0) = 1;
    }
    char* blk = self + 0x5bac;
    F(char*, blk, 8) = self;
    F(unsigned, blk, 0xc) = F(unsigned, lbl_8035F6BC, 0);
    F(unsigned, blk, 0x10) = F(unsigned, lbl_8035F6BC, 4);
    F(char*, self, 0x3e8) = blk;
    char* r23 = self + 0x22c;
    fn_8010F520(self, 0);
    F(int, self, 0x32c) = 12;
    fn_8011CACC(r23, nameBuf, (char*)p3, self);
    fn_8023B708(self, nameBuf, nameBuf, 0xffff, nameBuf2, 0xffff);
    char* r25 = self + 0x358;
    char* r24 = self + 0x138;
    char* r21 = self + 0x340;
    char* r29 = self + 0x40;
    for (GP(char)* pp = (GP(char)*)(self + 0x40c); pp <= (GP(char)*)(self + 0x438); pp++) {
        ((Sub*)(char*)*pp)->Go();
    }
    fn_8011D124(r23);
    fn_8010F268(self);
    float f31 = lbl_8035F730[0];
    float f30 = lbl_8035F740[0];
    F(float, pa, 0) = f31; F(float, pa, 8) = f31; F(float, pa, 4) = f31;
    F(float, self, 0x40) = f30;
    F(float, r29, 4) = f31; F(float, r29, 8) = f31; F(float, r29, 0xc) = f31; F(float, r29, 0x10) = f30;
    F(float, r29, 0x14) = f31; F(float, r29, 0x18) = f31; F(float, r29, 0x1c) = f31; F(float, r29, 0x20) = f30;
    F(float, pb, 0) = f31; F(float, pb, 8) = f31; F(float, pb, 4) = f31;
    F(float, self, 0x70) = f31; F(float, self, 0x78) = f31; F(float, self, 0x74) = f31;
    F(float, r25, 0) = f31; F(float, r25, 4) = f31; F(float, r25, 8) = f31;
    F(int, self, 0x6368) = 0; F(int, self, 0x218) = 0; F(int, self, 0x1dc) = 0;
    F(float, self, 0x36c) = f31;
    fn_8011512C(self, lbl_8035F6C4, 0, lbl_803D5280[0]);
    F(int, self, 0x364) = 1;
    F(char*, r24, 0x24) = r21;
    F(char*, r24, 0x20) = r29;
    fn_8010FA04(self);
    ((Slf*)self)->Call17();
    F(float, self, 0x224) = f31;
    F(float, self, 0x220) = f30;
    fn_80115A54(self, f30);
    fn_8023C384(self, 1);
    F(float, self, 0xb4) = lbl_8035F750[0];
    F(char*, self, 0xd8) = fn_8028AC10();
    fn_801CA53C(lbl_803D5340, self + 0x194, 0x10000);
    F(char, self, 0x1b8) = 10;
    F(float, self, 0x1b0) = lbl_8035F734[0];
    F(float, self, 0x1b4) = lbl_8035F748[0];
    F(float, self, 0x1c4) = lbl_8035F754[0];
    F(float, self, 0x1c0) = lbl_8035F758[0];
    fn_802FC268(lbl_804060DC, self + 0x1b0);
    if (fn_8023B958(self, lbl_80354E38, self + 0x6324)) fn_8023BD50(self, F(unsigned char, self, 0x6324), 1);
    if (fn_8023B958(self, lbl_8035F6D0, self + 0x6327)) fn_8023BD50(self, F(unsigned char, self, 0x6327), 0);
    if (fn_8023B958(self, lbl_8035F6DC, self + 0x6328)) fn_8023BD50(self, F(unsigned char, self, 0x6328), 0);
    if (fn_8023B958(self, lbl_8035F6B4, self + 0x6329)) fn_8023BD50(self, F(unsigned char, self, 0x6329), 0);
    if (fn_8023B958(self, lbl_80354E68, self + 0x632a)) fn_8023BD50(self, F(unsigned char, self, 0x632a), 0);
    if (fn_8023B958(self, lbl_80354E38, self + 0x6324)) fn_8023BD50(self, F(unsigned char, self, 0x6324), 0);
    if (fn_8023B958(self, lbl_8034F32C, self + 0x6325)) fn_8023BD50(self, F(unsigned char, self, 0x6325), 0);
    if (fn_8023B958(self, lbl_8035F6E4, self + 0x6326)) fn_8023BD50(self, F(unsigned char, self, 0x6326), 0);
    fn_8023B958(self, lbl_8035F6EC, self + 0x632c);
    F(float, self, 0x6338) = f30;
    F(float, self, 0x6334) = f30;
    if (fn_8023B958(self, lbl_8035C058, self + 0x632b)) {
        V3 tv;
        fn_8023BAB8(&tv.x, self, F(unsigned char, self, 0x632b));
        F(float, r25, 0) = tv.x; F(float, r25, 4) = tv.y; F(float, r25, 8) = tv.z;
        float lim = lbl_8035F75C[0];
        if (OGe(__builtin_fabsf(F(float, r25, 0)), lim) || OGe(__builtin_fabsf(F(float, r25, 8)), lim) ||
            OGt(F(float, r25, 4), lbl_8035F760[0]) || !OGe(F(float, r25, 4), lbl_8035F764[0])) {
            F(float, self, 0x358) = lbl_8035F730[0];
            F(float, r25, 8) = lbl_8035F76C[0];
            F(float, r25, 4) = lbl_8035F768[0];
        }
    } else {
        F(float, self, 0x358) = f31;
        F(char, self, 0x632b) = (char)0xff;
        F(float, r25, 8) = f31;
        F(float, r25, 4) = f31;
    }
    float z2 = lbl_8035F730[0];
    F(int, self, 0x6750) = 0;
    F(float, self, 0x6754) = z2;
    F(int, self, 0x6744) = 0;
    F(int, self, 0x6748) = 0;
    fn_8023B958(self, lbl_8034B96C, self + 0x632d);
    fn_8023B958(self, lbl_80350034, self + 0x632e);
    fn_8023B958(self, lbl_8035F6F4, self + 0x632f);
    fn_8023B958(self, lbl_8035F700, self + 0x6330);
    char* t = F(char*, F(char*, self, 0x80), 0x90);
    if (t) F(short, t, 0xa) = -1;
    char name2[256];
    char* ctx = lbl_803D53E4;
    fn_80190DEC(name2, F(char*, ctx, 0));
    fn_801CB128(ctx, lbl_8035F70C);
    F(char*, self, 0x204) = fn_802EC188(lbl_80405950, ctx, lbl_8035F718);
    F(char*, self, 0x208) = fn_802EC188(lbl_80405950, ctx, lbl_8035F720);
    char* ob2 = fn_802EC2C0(lbl_80405950, 0, 0);
    F(char*, self, 0x200) = ob2;
    F(short, ob2, 0x28) = 10;
    F(int, F(char*, self, 0x200), 0x2c) = 1;
    char* o2 = F(char*, self, 0x200);
    F(float, o2, 8) = lbl_8035F74C[0];
    F(float, o2, 4) = lbl_8035F740[0];
    fn_801CB128(ctx, name2);
    int b1 = fn_8023B9D0(self, F(unsigned char, self, 0x632f));
    if (b1) {
        char* x = fn_80286054(lbl_8035F728, self, b1, f31, f31);
        F(char*, self, 0x6188) = x;
        if (x) fn_8028741C(x, 0);
    }
    int b2 = fn_8023B9D0(self, F(unsigned char, self, 0x6330));
    if (b2) {
        float zz = lbl_8035F730[0];
        char* x = fn_80286054(lbl_8035F728, self, b2, zz, zz);
        F(char*, self, 0x618c) = x;
        if (x) fn_8028741C(x, 0);
    }
    o80 = F(char*, self, 0x80);
    F(int, self, 0x28) = 0;
    F(short, o80, 0x9a) = 0xf;
    F(float, F(char*, self, 0x80), 0xa4) = lbl_8035F740[0];
    char* o3 = F(char*, self, 0x80);
    F(unsigned short, o3, 0xaa) = F(unsigned short, o3, 0xaa) | 1;
    fn_8011A864(F(char*, self, 0x5bf8));
    F(int, self, 0x6508) = fn_80054FD4(lbl_80404EDC + 0x15c, lbl_80350DE4) != 0;
    F(int, self, 0x650c) = fn_80054FD4(lbl_80404EDC + 0x15c, lbl_80350EBC) != 0;
    F(int, self, 0x6510) = fn_80054FD4(lbl_80404EDC + 0x15c, lbl_80351058) != 0;
    int show = 1;
    int md = F(int, F(char*, lbl_80404F64, 0x3a0), 4);
    if ((F(unsigned, lbl_80399440 + 0x20, md * 0x34) & 0x80) || md == 0x34 || md == 0x2a || md == 2 || md == 8) show = 0;
    int m3 = F(int, F(char*, lbl_80404F64, 0x3a0), 4);
    if (m3 == 0x25 || m3 == 0x28 || m3 == 0x1e || m3 == 0x20 || m3 == 0x1f || m3 == 0x1d || m3 == 0x23 || m3 == 0x24) show = 1;
    fn_80051CB0(F(int, self, 0x60fc), show);
    if (F(int, lbl_80404EDC, 0x54b8) != 0) fn_80052554(show, self);
    F(int, F(char*, self, 0x5bf8), 0x218) = show;
    fn_8010C1D0(self, 1, show);
    F(unsigned, self, 0x108) = F(unsigned, self, 0x108) | 0x20000000;
    return ret;
}
