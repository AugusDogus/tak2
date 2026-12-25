#include "port/types.h"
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
struct Ring {
    GP(S32) data;
    S32 count;
    int Count() const { return count; }
    int Wrap(int i) const {
        int n = count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return i;
    }
    S32& At(int i) { i = Wrap(i); return data[i]; }
};
struct RingRef {
    GP(Ring) r;
    S32 owns;
    int Count() const { return r->Count(); }
    S32& Get(int i) const { return r->At(i); }
};
struct Mgr { S32 cur; S32 on; RingRef ring; GP(char) sel; };
extern "C" {
extern S32 lbl_804056A4;                 // variables changed
extern char lbl_8037A7D4[], lbl_8037A6BC[], lbl_8037A884[], lbl_8037A89C[], lbl_8037A680[],
    lbl_8037A8B0[], lbl_8037A8EC[], lbl_8037A8F8[], lbl_8037A900[], lbl_8037A8CC[];
int fn_801C1F04(Mgr*, const char*);      // select by name
Var* fn_801C63BC(char*, const char*);    // variable by name
char* fn_801C1E9C(Mgr*, const char*);    // element by name
char* String__ReadToken(const char*, const char*, char*, int, S32*);   // next token
void CmdCon__Print(void*, const char*, ...);   // message; in a3=0 a4=0 a5=0
void CmdCon__PrintNotify(void*, const char*, ...);   // info
void CmdCon__PrintError(void*, const char*, ...);   // warning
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
            CmdCon__PrintNotify(o, lbl_8037A7D4, elem);
            return 0;
        }
    }
    Var* v = fn_801C63BC(o->sel, vname);
    if (!v) {
        v = fn_801C63BC((char*)o->ring.Get(0), vname);
        if (!v) {
            if (fn_801C1F04(o, vname)) {
                CmdCon__PrintNotify(o, lbl_8037A6BC, vname);
                return 1;
            }
            CmdCon__PrintNotify(o, lbl_8037A884, vname);
            o->sel = save;
            return 0;
        }
    }
    if ((value && value[0]) || (v->flags & 8)) {
        if (v->flags & 1) {
            CmdCon__PrintError(o, lbl_8037A89C, vname);
            o->sel = save;
            return 0;
        }
        const char* sn = String__ReadToken(value, lbl_8037A680, tok, 0xff, &dot);
        char* se;
        if (!dot) {
            se = o->sel;
            sn = value;
        } else if (tok[0]) se = fn_801C1E9C(o, tok);
        else se = (char*)o->ring.Get(0);
        Var* src = se ? fn_801C63BC(se, sn) : 0;
        int r;
        if (!src || (src->flags & 2) || !src->Value(buf, 0xfff)) r = v->Set(value);
        else r = v->Set(buf);
        if (!r) {
            CmdCon__PrintError(o, lbl_8037A8B0, vname, value);
            o->sel = save;
            return 0;
        }
        v->Changed();
        if (!(v->flags & 4)) {
            bool ok = v->Value(buf, 0xfff) != 0;
            if (!ok) {
                CmdCon__PrintError(o, lbl_8037A8CC, vname);
                o->sel = save;
                return 0;
            }
            if (elem) CmdCon__PrintNotify(o, lbl_8037A8EC, elem, vname, buf);
            else CmdCon__PrintNotify(o, lbl_8037A8F8, vname, buf);
        }
        lbl_804056A4 = 1;
    } else {
        if (v->flags & 2) {
            CmdCon__PrintError(o, lbl_8037A900, vname);
            o->sel = save;
            return 0;
        }
        bool ok = v->Value(tok, 0xfff) != 0;
        if (!ok) {
            CmdCon__PrintError(o, lbl_8037A8CC, vname);
            o->sel = save;
            return 0;
        }
        if (elem) CmdCon__Print(o, lbl_8037A8EC, elem, vname, tok);
        else CmdCon__Print(o, lbl_8037A8F8, vname, tok);
    }
    o->sel = save;
    return 1;
}
