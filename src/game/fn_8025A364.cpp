#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_8018E650=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#define K(x) lbl_80381##x[0]
extern "C" {
extern const F32 lbl_80381734[];
extern const F32 lbl_80381738[];
extern const F32 lbl_8038173C[];
extern const F32 lbl_80381740[];
extern const F32 lbl_80381744[];
extern const F32 lbl_80381748[];
extern const F32 lbl_8038174C[];
extern const F32 lbl_80381750[];
extern const F32 lbl_80381754[];
extern const F32 lbl_80381758[];
extern const F32 lbl_8038175C[];
extern const F32 lbl_80381760[];
extern const F32 lbl_80381764[];
extern const F32 lbl_80381768[];
extern const F32 lbl_8038176C[];
extern const F32 lbl_80381770[];
extern const F32 lbl_80381774[];
extern char lbl_803808F8[];
extern char lbl_80380908[];
extern char lbl_80380910[];
extern char lbl_80380924[];
extern char lbl_80380934[];
extern char lbl_80380948[];
extern char lbl_80380958[];
extern char lbl_80380968[];
extern char lbl_80380970[];
extern char lbl_80380980[];
extern char lbl_8038098C[];
extern char lbl_80380990[];
extern char lbl_8038099C[];
extern char lbl_803809AC[];
extern char lbl_803809B4[];

int fn_8018E650(char*, const char*, ...);
void fn_801CDC88(void*, void*, char*, int, int, int, int);
void fn_801CDDE0(void*, void*, char*, int, float, float, float);
void fn_801CDC3C(void*, void*, char*, int, float, float, float);
void fn_801CDD8C(void*, void*, char*, int, float, float, float, float, float, float, float, float, float);
void fn_801CDCD0(void*, void*, char*, int, int);
void fn_801CDD18(void*, void*, char*, char*, int, int);
}
static inline void Props(char* o, char* p0, char* p1, char* p2, char* p3, char* p4, char* p5, char* p6, char* p7, char* p8)
{
    fn_801CDC3C(o, p0, lbl_80380948, -1, K(750), K(738), K(754));
    fn_801CDC3C(o, p1, lbl_80380958, -1, K(758), K(738), K(734));
    fn_801CDD8C(o, p2, lbl_80380968, -1, K(738), K(75C), K(738), K(760), K(760), K(760), K(744), K(744), K(744));
    fn_801CDCD0(o, p3, lbl_80380970, 0, -1);
    fn_801CDD18(o, p4, lbl_80380980, lbl_8038098C, 0x10, -1);
    fn_801CDD8C(o, p5, lbl_80380990, -1, K(738), K(738), K(738), K(768), K(768), K(768), K(764), K(764), K(764));
    fn_801CDD8C(o, p6, lbl_8038099C, -1, K(738), K(738), K(738), K(770), K(770), K(770), K(76C), K(76C), K(76C));
    fn_801CDD8C(o, p7, lbl_803809AC, -1, K(734), K(734), K(734), K(738), K(738), K(738), K(764), K(764), K(764));
    fn_801CDC3C(o, p8, lbl_803809B4, -1, K(734), K(738), K(774));
}
extern "C" void fn_8025A364(char* o)
{
    if (F(char*, o, 0x28))
        delete[] F(char*, o, 0x28);
    char* d = F(char*, o, 0x24);
    if (d) {
        char buf[0x80];
        int n = F(int, d, 8);
        for (int i = 0; i < n; i++) {
            fn_8018E650(buf, lbl_803808F8, i);
            char* e = F(char*, d, 0x3c) + i * 0x6c;
            if (F(int, e, 4) == 0)
                fn_801CDC88(o, e + 4, buf, 4, 0, 0x1f, -1);
            else
                fn_801CDC88(o, e + 4, buf, F(int, e, 4), 0, 0x1f, -1);
            fn_8018E650(buf, lbl_80380908, i);
            fn_801CDDE0(o, F(char*, d, 0x3c) + i * 0x6c + 0x54, buf, -1, K(734), K(738), K(73C));
            fn_8018E650(buf, lbl_80380910, i);
            fn_801CDC3C(o, F(char*, d, 0x3c) + i * 0x6c + 0x5c, buf, -1, K(740), K(738), K(744));
            fn_8018E650(buf, lbl_80380924, i);
            fn_801CDC3C(o, F(char*, d, 0x3c) + i * 0x6c + 0x60, buf, -1, K(734), K(738), K(748));
            fn_8018E650(buf, lbl_80380934, i);
            fn_801CDC3C(o, F(char*, d, 0x3c) + i * 0x6c + 0x64, buf, -1, K(738), K(738), K(74C));
        }
        Props(o, d + 0x40, d + 0x44, d + 0x48, d + 0x78, d + 0x7c, d + 0x8c, d + 0x98, d + 0xe8, d + 0x178);
    } else {
        F(int, o, 0x28) = 0;
        F(int, o, 0x24) = 0;
        Props(o, o + 0x2c, o + 0x30, o + 0x34, o + 0x40, o + 0x44, o + 0x54, o + 0x60, o + 0x6c, o + 0x78);
    }
}
