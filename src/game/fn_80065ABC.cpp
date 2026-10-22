#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Level table entry (0x34 bytes at lbl_80399440).
struct Level { char pad[8]; GP(char) name; char pad0c[8]; S32 sky; char pad18[8]; U32 flags; char pad24[4]; F32 loadValue; char pad2c[4]; S32 water; };
struct Clock { S32 f0; S32 f4; U32 f8; S32 fc; S32 fps; S32 f14; S32 f18; F32 frame; F32 f20; F32 f24; F32 rate; F32 f2c; F32 f30; char pad[8]; S32 mode; char pad40[8]; U32 f48; };
struct Name { GP(char) name; S32 id; };
struct Hud { char pad[0x198]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99(); virtual void v100(); virtual void Load(); };
struct Menu8 { char pad[8]; virtual void v0(); virtual void v1(); virtual void Load(char*); };
struct Menu198 { char pad[0x198]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99(); virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104(); virtual void v105(); virtual void Load(char*); };
struct V18 { char pad[0x18]; virtual void Dtor(int); };
extern "C" {
extern Level lbl_80399440[];
extern Clock lbl_803D525C;
extern Name lbl_8039AA98[];              // sound bank names and ids
extern int lbl_80404EE8, lbl_80404EE4, lbl_803C64B8, lbl_804058C8, lbl_80405684;
extern int lbl_8040576C, lbl_804056EC, lbl_804056F8, lbl_804056FC, lbl_804056F0, lbl_804056F4;
extern int lbl_80405700, lbl_80405704, lbl_80405708, lbl_8040570C, lbl_804056E8;
extern GP(char) lbl_80404EDC;               // save data
extern char* const lbl_80404F64;
extern GP(char) lbl_80405778;
extern GP(char) lbl_804056D4;
extern GP(char) lbl_8040577C;
extern GP(char) lbl_80405780;
extern GP(char) lbl_80405948;
extern GP(char) lbl_804060DC;
extern GP(char) lbl_80405788;
extern char lbl_803D6AD4[], lbl_803D53E4[], lbl_803E0370[], lbl_803D5340[], lbl_803D5328[];
extern char lbl_803D3C58[], lbl_803E0300[], lbl_803D617C[];
extern char lbl_80351AFC[], lbl_80351B08[], lbl_80351B18[], lbl_80351B28[], lbl_80351B38[];   // profiler names
extern char lbl_8034F37C[];              // "particles\Tak2Particles.dbl"
extern char lbl_8034C344[];              // "fonts\karavan"
extern char lbl_8034FF7C[];              // "takanimal"
extern char lbl_80351B44[];              // "particles\Tak2DirtyWaterParticles.dbl"
extern char lbl_80351B6C[];              // "particles\Tak2WaterParticles.dbl"
extern char lbl_8034F244[];              // ""
extern char lbl_80351B90[];              // "tables\SurfSurf.tbd"
extern char lbl_80351BA4[], lbl_80351BA8[], lbl_80351BB0[], lbl_80351BB8[], lbl_80351BC4[];   // Hot Lava Slow IceSlide Mud
extern char lbl_80351BC8[];              // "shell\frontend.dbl"
extern char lbl_8034CC00[];              // "shell\gadgets.dbl"
extern char lbl_80351BDC[];              // "visited"
extern char lbl_8034BB90[];              // ""
extern char lbl_80351BE4[];              // "savegameDisabled"
void fn_801BCCA8(int, char*, int);
void fn_802752B8(int);
void fn_801B8A0C(void);
void fn_802A52D0(char*);
void fn_80070DB8(char*);
int fn_8028C864(char*);                  // load particle library
void fn_802C78D8(char*);
void fn_80055000(char*, char*, int);
void fn_80056064(char*, float);
void fn_8006D1E4(char*);
unsigned fn_801BC6C4(void);
void fn_8029955C(void);                  // keep the loading screen alive
void fn_8006D858(char*, int);
char* fn_80068908(char*);
void fn_80055E38(char*, char*);
void fn_801C66FC(char*);
void fn_802D237C(float, float);
char* fn_80253A80(void*);
void fn_80253C70(void);
char* fn_800879A0(void*);
char* fn_8008871C(void*);
char* fn_801CD958(void*);
void fn_801CADA8(char*);
void fn_801CB128(char*, char*);
void fn_8004F318(void);
void fn_802F3C6C(char*);
void fn_802B3F94(int);
void fn_80053FF4(void);
void fn_80070900(void);
void fn_801CA50C(char*, int, void (*)(void));
void fn_801CA53C(char*, char*, int);
void fn_8028BF4C(char*, int, int, int);
void fn_8028C054(char*, char*, int);
int fn_8006A5AC(char*);
int fn_80067A48(char*, int);
int fn_80068928(char*);
int fn_80069F40(char*);
int fn_80069FC4(char*);
int fn_8006CAD8(char*);
void fn_8006D308(char*);
void fn_801CE824(char*, char*);
char* fn_801CE3A8(char*, char*, int);
void fn_801B4D80(char*);
void fn_802E7B90(char*);
void fn_801BCD70(int);                   // profiler begin
void fn_801BCE44(int);                   // profiler end
void fn_8006800C(char*, void*);
void fn_802DD1E0(char*, void*);
void fn_802FBDB4(char*, void*);
void fn_800669A0(char*);
void fn_8006E660(char*);
void fn_8006A754(char*, int, int);
void fn_80087A0C(char*, char*);
void fn_801CD1E0(char*, int, char*, char*);
void fn_80067FA8(char*, char*);
void fn_80190CB4(char*, char*);          // strcat
char* fn_800994A0(void*, char*);
char* fn_80082AB4(void*);
void fn_802DD274(char*, char*, float, float);
int fn_80068B68(char*);
void fn_8025BB40(char*, float);
void fn_8025BBB4(char*, float);
void fn_8025BC0C(char*, float);
void fn_8006D520(char*, int);
void fn_802992A8(int);
void fn_8011C6CC(char*);
void fn_8007177C(int, char*);
void fn_801C6760(char*);
void fn_800886C4(char*);
void fn_8006D18C(char*);
void fn_80066AC8(char*, int);
void fn_80056A40(char*);
void fn_8006CAFC(void);
void fn_8006CBD8(void);
void fn_80299138(int, void (*)(void), char*);
char* fn_8029ABE0(char*);
void fn_8029C088(char*, int);
void fn_8029A88C(char*);
void fn_802F7BEC(char*, int);
void fn_80070A18(char*);
void fn_802B8D10(int);
void fn_80299960(void);
void fn_80299590(int, int, int);
void fn_80054EBC(char*, char*, char*, int, int);
void fn_802D6DF4(char*);
void fn_802D7018(char*, char*);
float fn_802D2388(void);
float fn_802D23D4(void);
void fn_802D3004(char*, float, float);
void fn_802D89C8(char*, float, float, float, float, float);
void fn_802D309C(char*, float, float);
void fn_802D3EAC(char*);
void fn_802D3EEC(char*, int);
void fn_802C71CC(char*, int);
void fn_802C6DA8(char*, float, float);
void fn_802C722C(char*, int);
void fn_80278B1C(char*);
char* fn_8028B3F8(void);
char* fn_8029D534(char*, char*, float);
void fn_8029D5BC(char*, int);
}
static inline Level* Lv(char* o) { return &lbl_80399440[F(int, F(char*, o, 0x3a0), 4)]; }

// Load the current level into the world o. Returns 0 if a required part fails to load.
extern "C" int fn_80065ABC(char* o)
{
    char* lv = F(char*, o, 0x3a0);
    if (lbl_80404EE8 && lbl_80404EE4) F(int, lv, 0x20) = 7;
    if (!F(int, F(char*, o, 0x3a0), 0x20)) F(int, F(char*, o, 0x3a0), 0x20) = 1;
    F(int, F(char*, o, 0x3a0), 4) = lbl_803C64B8;
    F(int, F(char*, o, 0x3a0), 8) = F(int, lbl_80404EDC, 0xf4);
    int music = 0;
    unsigned fl = lbl_80399440[F(int, F(char*, lbl_80404F64, 0x3a0), 4)].flags;
    if ((fl & 0x10) || (F(int, lbl_80404EDC, 0xf0) && (fl & 0x40))) music = 1;
    if (music) {
        F(int, F(char*, o, 0x3a0), 0xc) = F(int, lbl_80404EDC, 0xf8);
        F(int, F(char*, o, 0x3a0), 0x10) = 2;
    } else {
        F(int, F(char*, o, 0x3a0), 0x10) = 1;
    }
    lbl_804058C8 = 0;
    fn_801BCCA8(0x22, lbl_80351AFC, 0);
    fn_801BCCA8(0x23, lbl_80351B08, 0);
    fn_801BCCA8(0x24, lbl_80351B18, 0);
    fn_801BCCA8(0x25, lbl_80351B28, 0);
    fn_801BCCA8(0x26, lbl_80351B38, 0);
    fn_802752B8(1);
    lbl_80405684 = 1;
    fn_801B8A0C();
    fn_802A52D0(lbl_803D6AD4);
    fn_80070DB8(o);
    if (!fn_8028C864(lbl_8034F37C)) return 0;
    fn_802C78D8(lbl_8034C344);
    if (Lv(o)->flags & 0x80) fn_80055000(lbl_80404EDC + 0x15c, lbl_8034FF7C, 0);
    fn_80056064(lbl_80404EDC + 0x549c, Lv(o)->loadValue);
    fn_8006D1E4(o);
    fn_801BC6C4();
    fn_8029955C();
    fn_8006D858(o, 0x200);
    fn_8029955C();
    fn_80055E38(lbl_80404EDC + 0x549c, fn_80068908(o));
    fn_801C66FC(fn_80068908(o));
    fn_802D237C(640.0f, 480.0f);
    int water = Lv(o)->water;
    char* part = 0;
    if (water == 1) part = lbl_80351B6C;
    else if (water == 2) part = lbl_80351B44;
    if (part && !fn_8028C864(part)) return 0;
    fn_8029955C();
    ((Hud*)F(char*, o, 0x388c))->Load();
    fn_8029955C();
    lbl_80405778 = fn_80253A80(::operator new(0xdc));
    fn_80253C70();
    fn_8029955C();
    F(char*, o, 0x38f8) = fn_800879A0(::operator new(8));
    F(char*, o, 0x38fc) = fn_8008871C(::operator new(1));
    lbl_804056D4 = fn_801CD958(::operator new(4));
    fn_801CADA8(lbl_803D53E4);
    fn_801CB128(lbl_803D53E4, lbl_8034F244);
    fn_8004F318();
    F(int, o, 0x44) = 2;
    F(int, o, 0x50) = 0;
    for (S32* p = (S32*)(o + 0x4c); p >= (S32*)(o + 0x48); p--) *p = 0;
    fn_8029955C();
    fn_802F3C6C(lbl_803E0370);
    fn_802B3F94(Lv(o)->sky);
    fn_80053FF4();
    fn_801CA50C(lbl_803D5340, 0xffff0000, fn_80070900);
    fn_801CA53C(lbl_803D5340, o + 4, 0x40000);
    fn_8028BF4C(lbl_803D5328, -0x101, -2, -1);
    for (Name* n = lbl_8039AA98; n->name; n++) fn_8028C054(lbl_803D5328, n->name, n->id);
    fn_8029955C();
    lbl_8040576C = 0x23;
    lbl_804056EC = 0xffff0054;
    lbl_804056F8 = 0x20027;
    lbl_804056FC = 0x20061;
    lbl_804056F0 = 0x2000f;
    lbl_804056F4 = 0x30037;
    lbl_80405700 = 0x200be;
    lbl_80405704 = 0x200bf;
    lbl_80405708 = 0x20000;
    lbl_8040570C = 0xffff;
    lbl_804056E8 = 0x2002d;
    if (!fn_8006A5AC(o)) return 0;
    fn_8029955C();
    if (!fn_80067A48(o, F(int, F(char*, o, 0x3a0), 4))) return 0;
    fn_8029955C();
    if (!fn_80068928(o)) return 0;
    fn_8029955C();
    if (!fn_80069F40(o)) return 0;
    fn_8029955C();
    if (!fn_80069FC4(o)) return 0;
    fn_8029955C();
    if (!fn_8006CAD8(o)) return 0;
    fn_8029955C();
    fn_8006D308(o);
    fn_8029955C();
    fn_801CE824(lbl_8040577C, lbl_80351B90);
    F(char*, o, 0x38e0) = fn_801CE3A8(lbl_80405780, lbl_80351BA4, -1);
    F(char*, o, 0x38e4) = fn_801CE3A8(lbl_80405780, lbl_80351BA8, -1);
    F(char*, o, 0x38e8) = fn_801CE3A8(lbl_80405780, lbl_80351BB0, -1);
    F(char*, o, 0x38ec) = fn_801CE3A8(lbl_80405780, lbl_80351BB8, -1);
    F(char*, o, 0x38f0) = fn_801CE3A8(lbl_80405780, lbl_80351BC4, -1);
    fn_8029955C();
    fn_801B4D80(lbl_803D3C58);
    fn_802E7B90(lbl_803E0300);
    fn_801BCD70(0x26);
    char box[0x100];
    fn_8006800C(o, box);
    fn_802DD1E0(lbl_80405948, box);
    fn_8029955C();
    fn_802FBDB4(lbl_804060DC, box);
    fn_8029955C();
    fn_801BCE44(0x26);
    if (F(char*, o, 0x3878) && F(int, F(char*, o, 0x3a0), 4) == 0x34) {
        ((Menu8*)F(char*, o, 0x3878))->Load(lbl_80351BC8);
        ((Menu198*)F(char*, o, 0x387c))->Load(lbl_8034CC00);
        ((Menu198*)F(char*, o, 0x3880))->Load(lbl_8034CC00);
    }
    fn_800669A0(o);
    fn_8006E660(o);
    F(int, lbl_80404EDC, 0xe8) = 0;
    F(float, lbl_80404EDC, 0xe4) = 0.0f;
    fn_8029955C();
    for (unsigned i = 0; i < F(unsigned, F(char*, o, 0x3a0), 0x10); i++) {
        char* l = F(char*, o, 0x3a0);
        S32* chk = (S32*)(l + 8);
        if (!((lbl_80399440[F(int, l, 4)].flags >> 7) & 1) && chk[i]) chk[i] = 0;
        fn_8006A754(o, ((S32*)(F(char*, o, 0x3a0) + 8))[i], 1);
    }
    for (unsigned i = F(unsigned, F(char*, o, 0x3a0), 0x10);
         i < F(unsigned, F(char*, o, 0x3a0), 0x10) + F(unsigned, F(char*, o, 0x3a0), 0x14); i++)
        fn_8006A754(o, ((S32*)(F(char*, o, 0x3a0) + 8))[i], 0);
    fn_8029955C();
    int ok = 1;
    fn_801BCD70(0x25);
    F(int, o, 0x3900) = 0;
    fn_80087A0C(F(char*, o, 0x38f8), fn_80068908(o));
    fn_801BCE44(0x25);
    fn_801CD1E0(lbl_803D53E4, F(int, F(char*, o, 0x3a0), 0x10) + F(int, F(char*, o, 0x3a0), 0x14), o + 0x54, o + 0x6c);
    fn_8029955C();
    char name[0x100];
    fn_80067FA8(o, name);
    fn_80190CB4(name, fn_80068908(o));
    char* w = fn_800994A0(::operator new(0x1e8), name);
    F(char*, o, 0x38f4) = w;
    if (!F(int, w, 0x118)) ok = 0;
    if (!ok) {
        if (w) ((V18*)w)->Dtor(3);
        F(char*, o, 0x38f4) = 0;
    }
    fn_8029955C();
    int t = F(int, F(char*, o, 0x3a0), 4);
    if (t == 0x2e || t == 0x33) F(char*, o, 0x2c) = fn_80082AB4(::operator new(0x44));
    for (unsigned i = 0; i < F(unsigned, o, 0x3e4); i++) {
        char* p = ((GP(char)*)(o + 0x3dc))[i];
        if (p) fn_802DD274(lbl_80405948, p, 15.0f, 0.6f);
    }
    fn_8029955C();
    if (!fn_80068B68(o)) return 0;
    fn_8029955C();
    fn_8029955C();
    fn_8025BB40(lbl_80405788, F(float, F(char*, o, 0x3a0), 0x28));
    fn_8025BBB4(lbl_80405788, F(float, F(char*, o, 0x3a0), 0x2c));
    fn_8025BC0C(lbl_80405788, F(float, F(char*, o, 0x3a0), 0x28));
    fn_8006D520(o, 1);
    Clock* c = &lbl_803D525C;
    float zero = 0.0f;
    float dt = (float)17u * 0.001f;
    c->mode = 3;
    c->f0 = 0;
    c->rate = dt;
    c->fps = 17;
    c->frame = dt;
    c->f8 = 0;
    c->f14 = 0;
    c->f18 = 0;
    c->f20 = zero;
    c->f24 = zero;
    c->f2c = zero;
    c->f30 = zero;
    fn_8029955C();
    fn_802992A8(2);
    F(float, o, 0x1bbc) = zero;
    fn_8029955C();
    F(int, o, 0x40c) = 0;
    fn_8011C6CC(F(char*, F(char*, o, 0x3dc), 0x5bf8));
    fn_8029955C();
    fn_8007177C(F(int, lbl_80404EDC, 0x54a4), F(char*, o, 0x38f8));
    fn_8029955C();
    F(int, F(char*, o, 0x38f8), 4) = 0;
    fn_801C6760(fn_80068908(o));
    fn_802752B8(0);
    lbl_80405684 = 0;
    fn_8029955C();
    fn_800886C4(F(char*, o, 0x38f8));
    fn_8006D18C(o);
    if (lbl_803C64B8 == 0x34) fn_80066AC8(o, 0);
    fn_80056A40(lbl_80404EDC + 0x549c);
    fn_80299138(1, fn_8006CAFC, o);
    fn_80299138(4, fn_8006CBD8, o);
    for (int i = 0; i < F(int, o, 0x3d8); i++) {
        char* v = ((GP(char)*)(o + 0x3d0))[i];
        if (F(int, fn_8029ABE0(v), 0x31c) == 1) fn_8029C088(v, 0);
        else fn_8029C088(v, 1);
        fn_8029A88C(v);
    }
    fn_802F7BEC(o + 0x1684, 1);
    fn_80070A18(o);
    fn_802B8D10(1);
    lbl_804058C8 = 1;
    fn_80299960();
    fn_80299590(2, 0, 0);
    F(int, o, 0x3910) = F(int, o, 0x40c) + 3;
    fn_80054EBC(lbl_80404EDC + 0x15c, lbl_80351BDC, lbl_8034BB90, F(int, F(char*, o, 0x3a0), 4), 1);
    fn_80055000(lbl_80404EDC + 0x15c, lbl_80351BE4, 0);
    if (F(int, F(char*, o, 0x3a0), 0x20) == 7) {
        char* txt = F(char*, o, 0x388c) + 0x6cf38;
        fn_802D6DF4(txt);
        fn_802D7018(F(char*, o, 0x388c) + 0x6cf38, Lv(o)->name);
        txt = F(char*, o, 0x388c) + 0x6cf38;
        float x = fn_802D2388() * 0.5f;
        fn_802D3004(txt, x, fn_802D23D4() * 0.85f);
        fn_802D89C8(F(char*, o, 0x388c) + 0x6cf38, 40.0f, -2.0f, 0.5f, 0.0f, 0.0f);
        fn_802D309C(F(char*, o, 0x388c) + 0x6cf38, 0.5f, 0.5f);
        fn_802D3EAC(F(char*, o, 0x388c) + 0x6cf38);
        fn_802D3EEC(F(char*, o, 0x388c) + 0x6cf38, 0);
        fn_802C71CC(F(char*, F(char*, o, 0x388c), 0x6d09c) + 0x304, 1);
        fn_802C6DA8(F(char*, F(char*, o, 0x388c), 0x6d09c) + 0x304, 0.0f, 1.0f);
        fn_802C6DA8(F(char*, F(char*, o, 0x388c), 0x6d09c) + 0x304, 2.0f, 1.0f);
        fn_802C6DA8(F(char*, F(char*, o, 0x388c), 0x6d09c) + 0x304, 5.0f, 0.0f);
        fn_802C722C(F(char*, F(char*, o, 0x388c), 0x6d09c) + 0x304, 0);
    }
    for (S32* p = (S32*)(o + 0x394); p <= (S32*)(o + 0x398); p++) *p = 1;
    F(int, lbl_803D617C, 0x38) = 1;
    fn_80278B1C(lbl_803D617C);
    char* sh = fn_8028B3F8();
    if (sh) {
        for (unsigned i = 0; i < F(unsigned, o, 0x3e4); i++) {
            char* p = ((GP(char)*)(o + 0x3dc))[i];
            if (p) fn_8029D5BC(fn_8029D534(F(char*, p, 0x80), sh, 1.0f), 1);
        }
    }
    c = &lbl_803D525C;
    if (c->f8 > c->f48) c->f8 -= c->f48;
    return 1;
}
