#include "port/types.h"
extern "C" void CMenuItem_dtor(void*, int);
extern "C" void fn_802CE3F8(void*, int);
extern "C" void CTextItem_dtor(void*, int);
struct Pg { char d[0x198]; virtual ~Pg(); };
struct Pg2 : Pg { char t[0x540 - 0x19c]; };
struct Page { char d[0x19c]; ~Page() { CMenuItem_dtor(this, 2); } };
struct M1 { char d[0x1ec]; ~M1() { CTextItem_dtor(this, 2); } };
struct Dlg { char d[0xab0c]; ~Dlg() { fn_802CE3F8(this, 2); } };
struct Sub : Page { Pg2 arr[12]; };
struct S { char base[0xab0c]; M1 m1; Dlg d1, d2; Sub sub; ~S() {} };
extern "C" void fn_80182028(S* w, int f) { w->~S(); fn_802CE3F8(w, f); }
