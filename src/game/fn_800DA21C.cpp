#include "port/types.h"
struct A { GP(char) v[1]; GP(char)& operator[](int i) { return v[i]; } };
struct L { GP(A) data; S32 n; };
extern "C" L lbl_803C6080[];
extern "C" int fn_800DA2A0(char*, int);
extern "C" int fn_800DA21C(int v) { for (int i = 0; i < lbl_803C6080[0].n; i++) if (fn_800DA2A0((*lbl_803C6080[0].data)[i], v)) return 1; return 0; }
