#include "port/types.h"
// ppcdiff-run: PPC_VRET=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_ZEROBSS=1
// ppcdiff-run: PPC_RET=fn_801C1E9C=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0
// Script variable (flags at +0: 1 read-only, 2 no value, 4 quiet, 8 trigger; vptr at +4).
struct Var {
    U32 flags;
    virtual void s0();
    virtual const char* Name();            // +0x10
    virtual const char* Type();            // +0x18
    virtual int Set(const char*);          // +0x20
    virtual int Value(char*, int);         // +0x28: text of the value
    virtual void Changed();                // +0x30
};
struct Ring { GP(S32) data; S32 count; };
struct RingRef {
    GP(Ring) r;
    S32 owns;
    int Get(int i) const {
        int n = r->count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return r->data[i];
    }
};
struct Mgr { S32 cur; S32 on; RingRef ring; GP(char) sel; };
extern "C" {
extern S32 lbl_804056A4;                 // variables changed
extern char lbl_8037A7D4[], lbl_8037A6BC[], lbl_8037A884[], lbl_8037A89C[], lbl_8037A680[],
    lbl_8037A8B0[], lbl_8037A8EC[], lbl_8037A8F8[], lbl_8037A900[], lbl_8037A8CC[];
int fn_801C1F04(Mgr*, const char*);      // select by name
Var* fn_801C63BC(char*, const char*);    // variable by name
char* fn_801C1E9C(Mgr*, const char*);    // element by name
char* fn_801C42E0(const char*, const char*, char*, int, S32*);   // next token
void fn_801C1A48(void*, const char*, ...);   // message; in a3=0 a4=0 a5=0
void fn_801C1B80(void*, const char*, ...);   // info
void fn_801C1AE4(void*, const char*, ...);   // warning
}
// "[element.]name [value]": print a variable, or set it (the value may name another variable as
// "element.name"). Typing an element's name selects it.
extern "C" int fn_801C3E94(Mgr* o, const char* elem, const char* vname, const char* value)
{
    char* save = o->sel;
    char tok[0x100];
    char buf[0x1000];
    int dot;
    if (elem) {
        if (!elem[0]) {
            o->sel = (char*)o->ring.Get(0);
        } else if (!fn_801C1F04(o, elem)) {
            fn_801C1B80(o, lbl_8037A7D4, elem);
            return 0;
        }
    }
    Var* v = fn_801C63BC(o->sel, vname);
    if (!v) {
        v = fn_801C63BC((char*)o->ring.Get(0), vname);
        if (!v) {
            if (fn_801C1F04(o, vname)) {
                fn_801C1B80(o, lbl_8037A6BC, vname);
                return 1;
            }
            fn_801C1B80(o, lbl_8037A884, vname);
            goto fail;
        }
    }
    if ((value && value[0]) || (v->flags & 8)) {
        if (v->flags & 1) {
            fn_801C1AE4(o, lbl_8037A89C, vname);
            goto fail;
        }
        {
            const char* rest = fn_801C42E0(value, lbl_8037A680, tok, 0xff, &dot);
            char* se;
            const char* sn;
            if (!dot) {
                se = o->sel;
                sn = value;
            } else {
                sn = rest;
                if (tok[0]) se = fn_801C1E9C(o, tok);
                else se = (char*)o->ring.Get(0);
            }
            Var* src = se ? fn_801C63BC(se, sn) : 0;
            int r;
            if (src && !(src->flags & 2) && src->Value(buf, 0xfff)) r = v->Set(buf);
            else r = v->Set(value);
            if (!r) {
                fn_801C1AE4(o, lbl_8037A8B0, vname, value);
                goto fail;
            }
            v->Changed();
            if (!(v->flags & 4)) {
                bool ok = v->Value(buf, 0xfff) != 0;
                if (!ok) goto novalue;
                if (elem) fn_801C1B80(o, lbl_8037A8EC, elem, vname, buf);
                else fn_801C1B80(o, lbl_8037A8F8, vname, buf);
            }
            lbl_804056A4 = 1;
            o->sel = save;
            return 1;
        }
    }
    {
        // print
        if (v->flags & 2) {
            fn_801C1AE4(o, lbl_8037A900, vname);
            goto fail;
        }
        bool ok = v->Value(tok, 0xfff) != 0;
        if (!ok) goto novalue;
        if (elem) fn_801C1A48(o, lbl_8037A8EC, elem, vname, tok);
        else fn_801C1A48(o, lbl_8037A8F8, vname, tok);
        o->sel = save;
        return 1;
    }
novalue:
    fn_801C1AE4(o, lbl_8037A8CC, vname);
fail:
    o->sel = save;
    return 0;
}
