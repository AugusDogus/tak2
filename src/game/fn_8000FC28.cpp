extern "C" {
extern char lbl_80345D08[];           // vtable: base class
extern char lbl_8036E0E8[];           // vtable: middle class
extern char lbl_8036D630[];           // vtable: most-derived class
extern char lbl_80345CF0[];           // vtable: polymorphic member at +0xf0
}
struct Block { char data[0xe8]; };
struct Obj {
    int base; void* vptr; Block mid;
    int ma; void* mvptr; struct MV { int w[3]; } mv;
    int i104; float f108, f10c, f110;
    int i114, i118, i11c, i120;
    float f124, f128;
    int i12c;
};
// Compiler-generated copy constructor of a three-level polymorphic class (vptr at +4), written
// as explicit stores: g++ synthesizes the real one out of line as __3ObjRC3Obj with _vt.*
// vtable symbols, neither of which can be bound to this address in a one-function unit.
// The base-class vtable store is dead (overwritten at once), as in the original. Fields were
// checked one by one against the original's loads/stores (floats at 0x108-0x110, 0x124-0x128).
extern "C" Obj* fn_8000FC28(Obj* d, const Obj* s) {
    d->vptr = lbl_80345D08;
    d->base = s->base;
    d->vptr = lbl_8036E0E8;
    d->mid = s->mid;
    d->mvptr = lbl_80345CF0;
    d->ma = s->ma;
    d->mv = s->mv;
    d->vptr = lbl_8036D630;
    d->i104 = s->i104;
    d->f108 = s->f108; d->f10c = s->f10c; d->f110 = s->f110;
    d->i114 = s->i114; d->i118 = s->i118; d->i11c = s->i11c; d->i120 = s->i120;
    d->f124 = s->f124; d->f128 = s->f128;
    d->i12c = s->i12c;
    return d;
}
