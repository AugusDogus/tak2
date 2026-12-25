#include "port/types.h"
struct A { S32 v[1]; S32& operator[](int i) { return v[i]; } };
extern "C" char* ts_PopInt(char*, int);
extern "C" void List__Set(char* p, int i) { char* t = ts_PopInt(p, i); int k = (int)ts_PopInt(p, i); int v = (int)ts_PopInt(p, i); (*PORT_F(GP(A), t, 0))[k] = v; }
