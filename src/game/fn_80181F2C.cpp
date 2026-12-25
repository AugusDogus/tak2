#include "port/types.h"
extern "C" void fn_8004C938(void*, int); extern "C" void fn_8004A2DC(void*, int); extern "C" void CMenuItem_dtor(void*, int); extern "C" void fn_8003D790(void*, int); extern "C" void fn_802D96D0(void*, int);
struct A { char d[0x1a8]; ~A() { fn_8003D790(this, 2); } };
struct Pg { char d[0x198]; virtual ~Pg(); };
struct Pg2 : Pg { char t[0x540 - 0x19c]; };
struct Page { char d[0x19c]; ~Page() { CMenuItem_dtor(this, 2); } };
struct C { char d[0x1e440 - 0x4258]; ~C() { fn_8004A2DC(this, 2); } };
struct D { char d[0x344e4 - 0x1e440]; ~D() { fn_8004C938(this, 2); } };
struct Sub : Page { Pg2 arr[12]; S32 gap; C c; };
struct S { char base[0x10]; A a; Sub sub; D dd; Page q0, q1, q2, q3, q4, q5; ~S() {} };
extern "C" void fn_80181F2C(S* w, int f) { w->~S(); fn_802D96D0(w, f); }
