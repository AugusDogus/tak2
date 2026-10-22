// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80190E70=5,fn_80190C20=0 PPC_POKE=0x803A0E1C=0 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80190E70=5,fn_80190C20=0,fn_80190D44=0 PPC_POKE=0x803A0E1C=0 PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_RET=fn_80190E70=5,fn_80190C20=1 PPC_POKE=0x803A0E1C=0,0x803A0E20=0x4a0 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80190E70=5,fn_80190C20=0 PPC_POKE=0x803A0E1C=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80190E70=5,fn_80190C20=0,fn_80190D44=0 PPC_POKE=0x803A0E1C=1 PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_RET=fn_80190E70=5,fn_80190C20=1 PPC_POKE=0x803A0E1C=1,0x803A0E20=0x4a0 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80190E70=5,fn_80190C20=0 PPC_POKE=0x803A0E1C=2 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80190E70=5,fn_80190C20=0,fn_80190D44=0 PPC_POKE=0x803A0E1C=2 PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_RET=fn_80190E70=5,fn_80190C20=1 PPC_POKE=0x803A0E1C=2,0x803A0E20=0x4a0 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80190E70=5,fn_80190C20=0 PPC_POKE=0x803A0E1C=3 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80190E70=5,fn_80190C20=0,fn_80190D44=0 PPC_POKE=0x803A0E1C=3 PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_RET=fn_80190E70=5,fn_80190C20=1 PPC_POKE=0x803A0E1C=3,0x803A0E20=0x4a0 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80190E70=0,fn_80190C20=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80190E70=0,fn_80190C20=0,fn_80190D44=0 PPC_SEEDSTUB=1 PPC_FEWVALS=3
#include "port/types.h"
#include "game/vtab.h"
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
extern "C" {
extern char lbl_803D55F4[], lbl_803D53E4[], lbl_803D5340[], lbl_803A0E18[];
extern GP(char) const lbl_80404F64;
extern S32 lbl_8040509C[];
extern S32 lbl_80405C00, lbl_80405BD8, lbl_80405BE4, lbl_80405BD4, lbl_80405BDC, lbl_80405BF8, lbl_80405BF0;
extern F32 lbl_8035B224[1], lbl_8035B228[1], lbl_8035B22C[1];
extern char lbl_8035B090[], lbl_8035B0A0[], lbl_8035A08C[], lbl_8035AE7C[], lbl_8035B0B0[], lbl_8035B0C0[], lbl_8035B0C8[], lbl_8035B0D4[];
extern char lbl_8035B0E8[], lbl_8035B0F0[], lbl_8035B104[], lbl_8035B10C[], lbl_8035B124[], lbl_8035B138[], lbl_8035B150[], lbl_8035B164[];
extern char lbl_8035B178[], lbl_8035B188[], lbl_8035B1A0[], lbl_8035A944[], lbl_8035B1B0[], lbl_8035B1C4[], lbl_8035ABA8[], lbl_8035ABB0[];
extern char lbl_8035B1DC[], lbl_8035B1F4[], lbl_8035B210[];
int fn_801E2198(char*);
void fn_8020B34C(char*);
void fn_801E1DFC(char*);
void fn_801E1E00(char*, const char*);
char* fn_801E1E58(char*, const char*, const char*);
int fn_801E1E04(char*, const char*, const char*);
float fn_801E1E30(char*, const char*, const char*);
int fn_80190E70(const char*);                // strlen
int fn_80190C20(const char*, const char*);   // strcmp
int fn_80190D44(const char*, const char*);   // stricmp
char* fn_8026C034(void);
int fn_8026C3A4(char*, char*, int);
char* fn_801CC020(char*, const char*, int);
char* fn_801CBA50(char*, const char*, int, int);
void fn_801CA53C(char*, char*, int);
void fn_80252418(char*);
char* fn_801BA0CC(int, int);
void* memset(void*, int, ...);
int fn_800AA4D4(char*);
void fn_80207D58(char*, int, int);
}
struct Hid { char pad[0x30]; VS8(a) VS3(b) virtual void V(int); };   // vptr at +0x30, entry 11

#define FL F(unsigned, p, 0x538)
// string option: key `key`, compared with literal `lit`; `eq` set/clear `mask` when equal, the opposite otherwise
#define OPT_SET_ON_EQ(key, lit, mask) { char* s = fn_801E1E58(lbl_803D55F4, key, key); if (s != 0) { if (fn_80190C20(lit, s) == 0) FL = FL | (mask); else FL = FL & ~(unsigned)(mask); } }
#define OPT_CLR_ON_EQ(key, lit, mask) { char* s = fn_801E1E58(lbl_803D55F4, key, key); if (s != 0) { if (fn_80190C20(lit, s) == 0) FL = FL & ~(unsigned)(mask); else FL = FL | (mask); } }

// Trigger zone setup from its settings section (trigger_type picks a row of the 32-byte type table lbl_803A0E18 whose
// word +8 gives the default flags in p+0x538; +4 the kind): per-kind boolean options adjust the flags, the camera
// location/focus (point or instance) is looked up, the optional spline path and mask list are created. Returns 0 when
// the object has no settings slot.
extern "C" int fn_800A99D8(char* p) {
    if (fn_801E2198(p) == 0) return 0;
    F(int, p, 0x520) = 1;
    F(unsigned, p, 0x10) = F(unsigned, p, 0x10) | lbl_80405C00;
    fn_8020B34C(p);
    F(int, p, 0x52c) = 0;
    F(int, p, 0x3f0) = 3;
    F(int, p, 0x524) = 0;
    fn_801E1DFC(lbl_803D55F4);
    fn_801E1E00(lbl_803D55F4, lbl_8035B090);
    F(int, p, 0x4ec) = -1;
    { char* s = fn_801E1E58(lbl_803D55F4, lbl_8035B0A0, lbl_8035A08C);
      if (s != 0) {
          for (int k = 0; fn_80190E70(F(char*, lbl_803A0E18, k * 32)) != 0; k++) {
              if (fn_80190C20(s, F(char*, lbl_803A0E18, k * 32)) == 0) { F(int, p, 0x4ec) = k; break; }
          }
      } }
    { unsigned fl = F(unsigned, lbl_803A0E18, F(int, p, 0x4ec) * 32 + 8);
      FL = fl;
      char* game = F(char*, lbl_80404F64, 0x3a0);
      if (F(int, game, 0x10) > 1 && (fl & 0x40000) != 0) FL = fl | 0x20000; }
    if (F(int, F(char*, lbl_80404F64, 0x3a0), 4) == 6 && fn_80190D44(F(char*, lbl_803A0E18, F(int, p, 0x4ec) * 32), lbl_8035AE7C) == 0)
        FL = FL | 0x80000;
    { int v = fn_801E1E04(lbl_803D55F4, lbl_8035B0B0, lbl_8035B0C0);
      if (v != 0x7fffffff && v != 0) ((Hid*)p)->V(1); }
    { char* s = fn_801E1E58(lbl_803D55F4, lbl_8035B0C8, lbl_8035B0C8);
      F(int, p, 0x51c) = 0;
      if (s != 0) {
          int r = fn_8026C3A4(fn_8026C034(), s, -1);
          F(int, p, 0x51c) = r;
          if (r == 0) F(int, p, 0x51c) = F(int, fn_8026C034(), 0);
      } }
    OPT_CLR_ON_EQ(lbl_8035B0D4, lbl_8035B0E8, 1)   // TRIGGER_ONLY_ONCE: "false" clears the bit
    int kind = F(int, lbl_803A0E18, F(int, p, 0x4ec) * 32 + 4);
    if (kind == 1) OPT_CLR_ON_EQ(lbl_8035B0F0, lbl_8035B104, 0x100)
    if (kind == 0) {
        OPT_CLR_ON_EQ(lbl_8035B10C, lbl_8035B0E8, 0x80)
        OPT_CLR_ON_EQ(lbl_8035B124, lbl_8035B0E8, 0x100)
        OPT_CLR_ON_EQ(lbl_8035B138, lbl_8035B0E8, 0x400)
    }
    if (kind == 3) {
        OPT_SET_ON_EQ(lbl_8035B10C, lbl_8035B104, 0x80)
        OPT_SET_ON_EQ(lbl_8035B124, lbl_8035B104, 0x100)
        OPT_SET_ON_EQ(lbl_8035B150, lbl_8035B104, 0x40)
        OPT_SET_ON_EQ(lbl_8035B164, lbl_8035B104, 0x4)
        OPT_SET_ON_EQ(lbl_8035B178, lbl_8035B104, 0x1)
    }
    if (kind == 2) {
        char* s = fn_801E1E58(lbl_803D55F4, lbl_8035B188, lbl_8035B188);
        if (s != 0 && fn_80190C20(lbl_8035B104, s) == 0) F(int, p, 0x53c) = 1;
    }
    { char* s = fn_801E1E58(lbl_803D55F4, lbl_8035B1A0, lbl_8035B1A0);
      if (s != 0 && fn_80190D44(s, lbl_8035A944) == 0) {
          F(int, p, 0x528) = 1;
          char* t = fn_801E1E58(lbl_803D55F4, lbl_8035B1B0, lbl_8035B1B0);
          char* n = fn_801E1E58(lbl_803D55F4, lbl_8035B1C4, lbl_8035B1C4);
          if (t != 0 && t[0] != 0 && n != 0 && n[0] != 0) {
              if (fn_80190C20(t, lbl_8035ABA8) == 0) {
                  char* r = fn_801CC020(lbl_803D53E4, n, 0);
                  if (r != 0) F(Vec3f, p, 0x4f8) = F(Vec3f, r, 0);
                  else F(int, p, 0x528) = 0;
              } else if (fn_80190C20(t, lbl_8035ABB0) == 0) {
                  char* r = fn_801CBA50(lbl_803D53E4, n, 0, 0);
                  if (r != 0) F(Vec3f, p, 0x4f8) = Vec3f(F(float, r, 0x40), F(float, r, 0x44), F(float, r, 0x48));
                  else F(int, p, 0x528) = 0;
              }
          } else F(int, p, 0x528) = 0;
          t = fn_801E1E58(lbl_803D55F4, lbl_8035B1DC, lbl_8035B1DC);
          n = fn_801E1E58(lbl_803D55F4, lbl_8035B1F4, lbl_8035B1F4);
          if (t != 0 && t[0] != 0 && n != 0 && n[0] != 0) {
              if (fn_80190C20(t, lbl_8035ABA8) == 0) {
                  char* r = fn_801CC020(lbl_803D53E4, n, 0);
                  if (r != 0) F(Vec3f, p, 0x504) = F(Vec3f, r, 0);
                  else F(int, p, 0x528) = 0;
              } else if (fn_80190C20(t, lbl_8035ABB0) == 0) {
                  char* r = fn_801CBA50(lbl_803D53E4, n, 0, 0);
                  if (r != 0) F(Vec3f, p, 0x504) = Vec3f(F(float, r, 0x40), F(float, r, 0x44), F(float, r, 0x48));
                  else F(int, p, 0x528) = 0;
              }
          } else F(int, p, 0x528) = 0;
          float f = fn_801E1E30(lbl_803D55F4, lbl_8035B210, lbl_8035B210);
          F(float, p, 0x510) = f;
          if (f == lbl_8035B224[0]) F(float, p, 0x510) = lbl_8035B228[0];
      } else F(int, p, 0x528) = 0;
    }
    if ((FL & 2) != 0) F(unsigned, p, 0x10) = F(unsigned, p, 0x10) | lbl_80405BD8;
    if ((FL & 0x800) != 0) fn_801CA53C(lbl_803D5340, p + 0x194, 0x20000);
    if ((FL & 0x40) != 0) {
        fn_80252418(p);
        if ((FL & 0x20000) != 0) {
            char* m = fn_801BA0CC(0x44, 8);
            F(char*, p, 0x540) = m;
            memset(m, 0, 0x44);
        }
    }
    if (fn_800AA4D4(p) != -1) fn_80207D58(p, lbl_8040509C[fn_800AA4D4(p)], 0);
    unsigned v = lbl_80405BE4;
    if ((FL & 0x8000) == 0) {
        if ((FL & 0x80) != 0) v = v | lbl_80405BD4;
        if ((FL & 0x100) != 0) v = v | lbl_80405BDC;
        if ((FL & 0x4000) != 0) v = v | lbl_80405BF8;
    }
    F(unsigned, p, 0x37c) = v & (lbl_80405BF0 | lbl_80405BE4);
    fn_8020B34C(p);
    F(int, p, 0x534) = 0;
    if ((FL & 0x400) != 0) { F(int, p, 0x520) = 0; fn_8020B34C(p); }
    if ((FL & 4) != 0) F(unsigned, p, 0x10) = F(unsigned, p, 0x10) & ~(unsigned)lbl_80405C00;
    F(float, p, 0x514) = lbl_8035B22C[0];
    F(float, p, 0x4f0) = lbl_8035B22C[0];
    return 1;
}
