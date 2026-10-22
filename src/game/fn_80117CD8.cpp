#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x220]; virtual int F(); };
struct W { char pad[4]; VS8(a) VS4(b) virtual int G(); };
struct A { GP(W) v[1]; GP(W)& operator[](int i) { return v[i]; } };
extern "C" int fn_80117CD0(char*);
extern "C" int fn_80252468(char*);
extern "C" int fn_80117CD8(char* p) { int a = fn_80117CD0(p); int b = PORT_F(GP(V), p, 0x5bf8)->F(); int c = fn_80252468(p); int d = (*(A*)(p + 0x40c))[PORT_F(S32, p, 0x32c)]->G(); return a + b + c + d; }
