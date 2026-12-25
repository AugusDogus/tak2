#include "port/types.h"
extern "C" {
extern F32 lbl_80381E34[];
float fn_80268734(void* p);
int fn_8026864C(void* p);
}
extern "C" int VoiceReclaim__IsQuieter(int a, char* p, char* q)
{
    float fp = fn_80268734(p);
    float fq = fn_80268734(q);
    float d = fp - fq;
    if (__builtin_fabsf(d) < lbl_80381E34[0]) {
        unsigned ip = fn_8026864C(p);
        unsigned iq = fn_8026864C(q);
        return ip < iq;
    }
    return fp < fq;
}
