// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
#include "port/types.h"
#include "game/vtab.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern char lbl_803D55F4[], lbl_803D53E4[], lbl_8034BB90[];
extern const F32 lbl_8035BE08[1], lbl_8035BE0C[1], lbl_8035BE10[1];
extern char lbl_80355724[], lbl_8035BC70[], lbl_8035BC7C[], lbl_8035BC8C[], lbl_8035BC98[], lbl_8035BCA4[], lbl_8035BCB0[], lbl_8035BCBC[], lbl_8035BCCC[], lbl_8035BCD4[], lbl_8035BCE0[], lbl_8035BCE8[], lbl_8035BCF0[], lbl_8035BCFC[], lbl_8035BD0C[], lbl_8035BD14[], lbl_8035BD24[], lbl_8035BD30[], lbl_8035BD40[], lbl_8035BD48[], lbl_8035BD58[], lbl_8035BD60[], lbl_8035BD6C[], lbl_8035BD80[], lbl_8035BD90[], lbl_8035BDA0[], lbl_8035BDB0[], lbl_8035BDC0[], lbl_8035BDD0[], lbl_8035BDDC[], lbl_8035BDEC[], lbl_8035BDFC[];
void fn_800D0554(char*);
void fn_801E1DF8(char*, int, int);
int fn_801E1E04(char*, const char*, const char*);
float fn_801E1E30(char*, const char*, const char*);
char* fn_801E1E58(char*, const char*, const char*);
int fn_80190D44(const char*, const char*);   // strcmp
char* fn_80190DEC(char*, const char*);       // strcpy
int fn_801CC020(char*, const char*, int);
char* fn_8026C034(void);
int fn_8026C3A4(char*, char*, int);
void fn_800B557C(char*);
void fn_80205B5C(char*, float, float, float);
}
struct Slot { char pad[0xa0]; VS8(a) VS3(b) virtual void V(int); };   // object at p+0x40c, vptr at +0xa0, entry 11

// Per-frame setup of an actor of the "cycle" class: reloads its tuning values from the settings registry (integers
// keep their old value when the registry returns the 0x7fffffff sentinel, floats when it returns lbl_8035BE08), derives
// the squared radii, clears the work arrays and, for type 0xb, reads the extra strings; without a live registry
// slot (p+0x264 == 0) it only restarts the controller.
extern "C" void fn_800B4DAC(char* p) {
    fn_800D0554(p);
    if (F(int, p, 0x264) != 0) {
        fn_801E1DF8(lbl_803D55F4, F(int, p, 0x1b4), F(int, p, 0x1b0));
    { int v = fn_801E1E04(lbl_803D55F4, lbl_8035BC70, lbl_8035BC70); if (v != 0x7fffffff) F(int, p, 0x824) = v; }
    { int v = fn_801E1E04(lbl_803D55F4, lbl_8035BC7C, lbl_8035BC7C); if (v != 0x7fffffff) F(int, p, 0x828) = v; }
    { int v = fn_801E1E04(lbl_803D55F4, lbl_8035BC8C, lbl_8035BC8C); if (v != 0x7fffffff) F(int, p, 0x82c) = v; }
    { float v = fn_801E1E30(lbl_803D55F4, lbl_8035BC98, lbl_8035BC98); if (v != lbl_8035BE08[0]) F(float, p, 0x834) = v; }
    { float v = fn_801E1E30(lbl_803D55F4, lbl_8035BCA4, lbl_8035BCA4); if (v != lbl_8035BE08[0]) F(float, p, 0x83c) = v; }
    { float v = fn_801E1E30(lbl_803D55F4, lbl_8035BCB0, lbl_8035BCB0); if (v != lbl_8035BE08[0]) F(float, p, 0x844) = v; }
    { float v = fn_801E1E30(lbl_803D55F4, lbl_8035BCBC, lbl_8035BCBC); if (v != lbl_8035BE08[0]) F(float, p, 0x84c) = v; }
    { float v = fn_801E1E30(lbl_803D55F4, lbl_8035BCCC, lbl_8035BCCC); if (v != lbl_8035BE08[0]) F(float, p, 0x830) = v; }
    { int v = fn_801E1E04(lbl_803D55F4, lbl_8035BCD4, lbl_8035BCD4); if (v != 0x7fffffff) F(int, p, 0x858) = v; }
    { int v = fn_801E1E04(lbl_803D55F4, lbl_8035BCE0, lbl_8035BCE0); if (v != 0x7fffffff) F(int, p, 0x860) = (v != 0); }
    { int v = fn_801E1E04(lbl_803D55F4, lbl_8035BCE8, lbl_8035BCE8); if (v != 0x7fffffff) F(int, p, 0x868) = (v != 0); }
    { int v = fn_801E1E04(lbl_803D55F4, lbl_8035BCF0, lbl_8035BCF0); if (v != 0x7fffffff) F(int, p, 0x86c) = (v != 0); }
    { int v = fn_801E1E04(lbl_803D55F4, lbl_8035BCFC, lbl_8035BCFC); if (v != 0x7fffffff) F(int, p, 0x85c) = (v != 0); }
    { int v = fn_801E1E04(lbl_803D55F4, lbl_8035BD0C, lbl_8035BD0C); if (v != 0x7fffffff) F(int, p, 0x874) = (v != 0); }
    { int v = fn_801E1E04(lbl_803D55F4, lbl_8035BD14, lbl_8035BD14); if (v != 0x7fffffff) F(int, p, 0x870) = (v != 0); }
    { int v = fn_801E1E04(lbl_803D55F4, lbl_8035BD24, lbl_8035BD24); if (v != 0x7fffffff) F(int, p, 0x878) = (v != 0); }
    { int v = fn_801E1E04(lbl_803D55F4, lbl_8035BD30, lbl_8035BD30); if (v != 0x7fffffff) F(int, p, 0x87c) = (v != 0); }
    { int v = fn_801E1E04(lbl_803D55F4, lbl_8035BD40, lbl_8035BD40); if (v != 0x7fffffff) F(int, p, 0x880) = (v != 0); }
    { float v = fn_801E1E30(lbl_803D55F4, lbl_8035BD48, lbl_8035BD48); if (v != lbl_8035BE08[0]) F(float, p, 0x884) = v; }
    { float v = fn_801E1E30(lbl_803D55F4, lbl_8035BD58, lbl_8035BD58); if (v != lbl_8035BE08[0]) F(float, p, 0x888) = v; }
    { float v = fn_801E1E30(lbl_803D55F4, lbl_8035BD60, lbl_8035BD60); if (v != lbl_8035BE08[0]) F(float, p, 0x854) = v; }
        F(float, p, 0x838) = F(float, p, 0x834) * F(float, p, 0x834);
        F(float, p, 0x840) = F(float, p, 0x83c) * F(float, p, 0x83c);
        F(float, p, 0x848) = F(float, p, 0x844) * F(float, p, 0x844);
        F(float, p, 0x850) = F(float, p, 0x84c) * F(float, p, 0x84c);
        F(int, p, 0x894) = 0;
        F(int, p, 0x8dc) = 0;
        F(int, p, 0x8e0) = 0;
        for (int k = 0; k < 3; k++) F(int, p, 0x8a4 - 4 * k) = 0;
        F(int, p, 0x864) = 0;
        F(float, p, 0x890) = lbl_8035BE0C[0];
        F(int, p, 0x898) = 0;
        if (F(int, p, 0x878) != 0) F(int, p, 0x88c) = fn_801E1E04(lbl_803D55F4, lbl_8035BD6C, lbl_8035BD6C);
        else F(int, p, 0x88c) = -1;
        if (F(int, p, 0x870) != 0 && F(int, p, 0x824) != 1) {
            for (int k = 0; k < 5; k++) F(int, p, 0xabc - 4 * k) = 0;
            { char* s = fn_801E1E58(lbl_803D55F4, lbl_8035BD80, lbl_8035BD80); if (fn_80190D44(s, lbl_8034BB90) != 0) F(int, p, 0xaac) = fn_801CC020(lbl_803D53E4, s, 0); }
            { char* s = fn_801E1E58(lbl_803D55F4, lbl_8035BD90, lbl_8035BD80); if (fn_80190D44(s, lbl_8034BB90) != 0) F(int, p, 0xab0) = fn_801CC020(lbl_803D53E4, s, 0); }
            { char* s = fn_801E1E58(lbl_803D55F4, lbl_8035BDA0, lbl_8035BD80); if (fn_80190D44(s, lbl_8034BB90) != 0) F(int, p, 0xab4) = fn_801CC020(lbl_803D53E4, s, 0); }
            { char* s = fn_801E1E58(lbl_803D55F4, lbl_8035BDB0, lbl_8035BD80); if (fn_80190D44(s, lbl_8034BB90) != 0) F(int, p, 0xab8) = fn_801CC020(lbl_803D53E4, s, 0); }
            { char* s = fn_801E1E58(lbl_803D55F4, lbl_8035BDC0, lbl_8035BD80); if (fn_80190D44(s, lbl_8034BB90) != 0) F(int, p, 0xabc) = fn_801CC020(lbl_803D53E4, s, 0); }
        }
        if (F(int, p, 0x824) == 0xb) {
            { int v = fn_801E1E04(lbl_803D55F4, lbl_8035BDD0, lbl_8035BDD0); if (v != 0x7fffffff) F(int, p, 0x894) = v; }
            { float v = fn_801E1E30(lbl_803D55F4, lbl_80355724, lbl_80355724); if (v != lbl_8035BE08[0]) F(float, p, 0x890) = v; }
            { int v = fn_801E1E04(lbl_803D55F4, lbl_8035BDDC, lbl_8035BDDC); if (v != 0x7fffffff) F(int, p, 0x870) = (v != 0); }
            { char* s = fn_801E1E58(lbl_803D55F4, lbl_8035BDEC, lbl_8035BDEC); if (s != 0) fn_80190DEC(p + 0x7ec, s); }
        }
        if (F(int, p, 0x868) != 0) {
            char* q = p + 0x8a8;
            { char* s = fn_801E1E58(lbl_803D55F4, lbl_8035BDFC, lbl_8035BDFC); if (s != 0) fn_80190DEC(q, s); }
            int r = fn_8026C3A4(fn_8026C034(), q, -1);
            ((Slot*)(p + 0x40c))->V(r);
        }
        for (int k = 0; k < 5; k++) F(int, p, 0x9a0 - 4 * k) = 0;
    } else {
        fn_800B557C(p);
        fn_80205B5C(p, F(float, p, 0x91c), lbl_8035BE0C[0], lbl_8035BE0C[0]);
        F(int, p, 0x864) = 1;
        F(int, p, 0x3f0) = 5;
    }
    if (F(int, p, 0x824) == 0) {
        F(float, p, 0x84c) = lbl_8035BE10[0];
        F(float, p, 0x850) = lbl_8035BE10[0];
    }
}
