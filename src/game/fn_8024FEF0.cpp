#include "port/types.h"
#include "game/vtab.h"
struct Obj { char pad[0xc]; GP(char) list; GP(char) d10; };
struct H { char pad[0x34]; VS1(a) virtual int S1(); virtual int S2(int); virtual int S3(int, int); virtual int S4(Obj*, char*); };
extern "C" {
extern const char lbl_80380A40[];
int BoneChain__SetName(H*, char*);
int strlen(char*);
int sprintf(char*, const char*, ...);
int Skeleton__FindBoneByName(char*, S32*, char*);
}
extern "C" int BoneChain__BindNumberedBones(H* h, Obj* a, char* name, char* d)
{
    if (BoneChain__SetName(h, name)) {
        int n = 1;
        int k = 16 - strlen(name);
        if (k > 0) {
            do {
                n *= 10;
                if (--k <= 0)
                    break;
            } while (n <= 0xccccccc);
            if (k > 0)
                n = 0x7fffffff;
        }
        char* list = a->list;
        int p = 1;
        char buf[0x18];
        int out;
        while (p < n) {
            sprintf(buf, lbl_80380A40, name, p);
            if (Skeleton__FindBoneByName(list, &out, buf) == 0)
                break;
            p++;
        }
        if (h->S2(p)) {
            int i = 1;
            for (; i < p; i++) {
                sprintf(buf, lbl_80380A40, name, i);
                Skeleton__FindBoneByName(list, &out, buf);
                if (!h->S3(i, out))
                    return h->S1();
            }
            if (d == 0)
                d = (char*)a + 0x10;
            if (h->S4(a, d))
                return 1;
        }
    }
    return h->S1();
}
