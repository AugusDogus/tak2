#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_VRET=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" {
void* memset(void*, int, unsigned);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned);
}
#endif
template <class T> struct Array {
    GP(T) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clearOnFree;
    S32 f14;
    int Insert(int i, const T& v)
    {
        if (count == cap) {
            int oldSize = count * sizeof(T);
            int newSize = (count + grow) * sizeof(T);
            T* nd = (T*)PORT_NEW_ARR(char, newSize);
            if (!nd) return 0;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data) PORT_DELETE(data);
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        T* d = data;
        T* at = d + i;
        int tail = count - i;
        if (tail) memmove(at + 1, at, tail * sizeof(T));
        d[i] = v;
        count++;
        return 1;
    }
    int Add(const T& v) { return Insert(count, v); }
};
struct Var;
struct Mgr { char pad[0xc]; GP(Array<GP(Var)>) vars; };
struct V3 { F32 x, y, z; };
struct Layer { char pad[0x45]; char kind[0x23]; F32 u, v; char pad2[0x40]; Layer() {} };
// One water description (0x860 bytes, reset by fn_802FDC60).
struct Water {
    S32 on; F32 w, h; char pad[0x90]; Layer layer[5]; char pad2[4]; V3 pos; F32 f41c; char pad3[0x440];
};
// The same as stored in the level archive.
struct Rec { char pad[0x20]; char name[0x20]; F32 size; V3 pos; F32 w; F32 f54; F32 h; F32 f5c; };
struct Table { U16 count; };
extern "C" {
extern GP(void) lbl_804056A0;
extern S32 lbl_803D53F4[];
extern S32 lbl_804060DC;
void fn_8029955C(void);
int fn_8018E650(char*, const char*, ...);
void fn_802FF584(const char*, char*, char*);
int fn_801C2160(void*, char*);
Var* fn_80306678(void*, char*, const char*);
Table* fn_80274F60(int, const char*, int, int);
Rec* fn_80275B34(Table*, int);
void fn_802FBA34(Water*);
int fn_802FBA54(char*, char*, Water*);
int fn_80190D44(const char*, const char*);
int fn_802FBA74(int, Water*, Rec*);
int fn_802FBC08(Mgr*, char*, char*);
}
extern "C" int fn_802FBDB4(Mgr* o, char* path)
{
    char file[0x20];
    char full[0x100];
    int k;
    for (k = 0; k < 16; k++) {
        fn_8029955C();
        fn_8018E650(file, "watere%d", k);
        fn_802FF584("var", file, full);
        if (fn_801C2160(lbl_804056A0, full))
            o->vars->Add(fn_80306678(operator new(4), file, "var"));
    }
    Table* t = fn_80274F60(0x610, "1000", lbl_803D53F4[0], 0);
    if (t) {
        for (unsigned i = 0; i < t->count; i++) {
            fn_8029955C();
            Rec* r = fn_80275B34(t, i);
            if (r) {
                Water w;
                fn_802FBA34(&w);
                if (fn_802FBA54(path, r->name, &w)) {
                    w.pos = r->pos;
                    w.w = r->w;
                    w.h = r->h;
                    w.f41c = r->f5c;
                    w.on = 1;
                    float su = w.w / r->size;
                    float sv = w.h / r->size;
                    for (int m = 0; m < 5; m++) {
                        if (fn_80190D44(w.layer[m].kind, "DISTORT") != 0) {
                            w.layer[m].u *= su;
                            w.layer[m].v *= sv;
                        }
                    }
                    fn_802FBA74(lbl_804060DC, &w, r);
                }
            }
        }
    } else {
        for (k = 0; k < 16; k++) {
            fn_8029955C();
            fn_8018E650(file, "waterp%d", k);
            fn_802FF584(path, file, full);
            if (fn_801C2160(lbl_804056A0, full)) fn_802FBC08(o, path, file);
        }
    }
    return 1;
}
