#include "port/types.h"
struct ParamSet {
    char p0[0x18];
    GP(void) vt;
    char p1c[8];
    char vars[0xf0];
};
extern "C" {
extern GP(char) gTuning;   // parameter database
extern char lbl_8038A828[];
extern char lbl_8038B098[];     // vtable of SpriteEffectVars
ParamSet* TuningTable__FindByName(char*, const char*, int);   // find
int fn_801CDA94(void*);                          // base constructor
void TuningTable__Load(void*, const char*, const char*);
void fn_801CDA84(char*, void*);                   // add
}
struct SpriteEffectVars : ParamSet {
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
    SpriteEffectVars()
    {
        fn_801CDA94(this);
        vt = lbl_8038B098;
    }
};
static inline ParamSet* FindOrCreate(char* db, const char* name, const char* type)
{
    ParamSet* s = TuningTable__FindByName(db, name, 0xf0);
    if (!s) {
        s = new SpriteEffectVars;
        TuningTable__Load(s, name, type);
        fn_801CDA84(db, s);
    }
    return s;
}
struct SpriteEffect { GP(char) vars; };
extern "C" SpriteEffect* fn_80306678(SpriteEffect* o, const char* name)
{
    o->vars = FindOrCreate(gTuning, name, lbl_8038A828)->vars;
    return o;
}
