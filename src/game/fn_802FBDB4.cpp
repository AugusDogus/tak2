#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_VRET=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const char lbl_8038A81C[], lbl_8038A82C[], lbl_8038A028[], lbl_8038A714[];
extern char lbl_8038A828[];
extern S32 lbl_804056A0;
extern S32 lbl_803D53F4;
extern S32 lbl_804060DC;
void fn_8029955C(void);
void fn_8018E650(char*, const char*, ...);
void fn_802FF584(void*, char*, char*);
int fn_801C2160(int, char*);
void* fn_80306678(void*, char*, void*);
char* fn_80274F60(int, const char*, int, int);
char* fn_80275B34(void*, int);
void fn_802FBA34(void*);
int fn_802FBA54(void*, char*, void*);
int fn_80190D44(const char*, const char*);
void fn_802FBA74(int, void*, void*);
void fn_802FBC08(void*, void*, char*);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned);
void* memset(void*, int, unsigned);
}
struct PList {
    GP(GP(char)) data;
    S32 count, cap, grow, clearOnFree, f14;
    int Add(char* const& v)
    {
        int i = count;
        if (count == cap) {
            int oldSize = count * 4 /* guest pointer size */;
            int newSize = (count + grow) * 4 /* guest pointer size */;
            GP(char)* nd = (GP(char)*)new char[newSize];
            if (!nd)
                return 0;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data)
                    delete data;
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree)
                memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        GP(char)* d = data;
        GP(char)* at = d + i;
        int tail = count - i;
        if (tail)
            memmove(at + 1, at, tail * 4 /* guest pointer size */);
        d[i] = v;
        count++;
        return 1;
    }
};
extern "C" int fn_802FBDB4(char* o, void* path)
{
    char buf8[0x20];
    char name[0x100];
    char big[0x420];
    int k;
    for (k = 0; k <= 15; k++) {
        fn_8029955C();
        fn_8018E650(buf8, lbl_8038A81C, k);
        fn_802FF584(lbl_8038A828, buf8, name);
        if (fn_801C2160(lbl_804056A0, name)) {
            char* p = (char*)fn_80306678(operator new(4), buf8, lbl_8038A828);
            F(PList*, o, 0xc)->Add(p);
        }
    }
    char* blk = fn_80274F60(0x610, lbl_8038A028, lbl_803D53F4, 0);
    if (blk) {
        unsigned i = 0;
        while (i < F(unsigned short, blk, 0)) {
            fn_8029955C();
            unsigned nx = i + 1;
            char* q = fn_80275B34(blk, i);
            if (q) {
                char* s = q + 0x20;
                fn_802FBA34(big);
                if (fn_802FBA54(path, s, big)) {
                    F(float, big, 0x410) = F(float, q, 0x44);
                    F(float, big, 0x414) = F(float, q, 0x48);
                    F(float, big, 0x418) = F(float, q, 0x4c);
                    F(float, big, 0x41c) = F(float, q, 0x5c);
                    F(float, big, 4) = F(float, q, 0x50);
                    F(float, big, 8) = F(float, q, 0x58);
                    F(int, big, 0) = 1;
                    float a = F(float, q, 0x58) / F(float, q, 0x40);
                    float b = F(float, q, 0x50) / F(float, q, 0x40);
                    for (int m = 0; m < 5; m++) {
                        if (fn_80190D44(big + 0xe1 + m * 0xb0, lbl_8038A714) != 0) {
                            F(float, big, 0x108 + m * 0xb0 - 4) = F(float, big, 0x108 + m * 0xb0 - 4) * b;
                            F(float, big, 0x108 + m * 0xb0) = F(float, big, 0x108 + m * 0xb0) * a;
                        }
                    }
                    fn_802FBA74(lbl_804060DC, big, q);
                }
            }
            i = nx;
        }
    } else {
        for (k = 0; k <= 15; k++) {
            fn_8029955C();
            fn_8018E650(buf8, lbl_8038A82C, k);
            fn_802FF584(path, buf8, name);
            if (fn_801C2160(lbl_804056A0, name))
                fn_802FBC08(o, path, buf8);
        }
    }
    return 1;
}
