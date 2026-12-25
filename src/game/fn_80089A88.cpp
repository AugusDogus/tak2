#include "port/types.h"
#include "game/vtab.h"
struct Flags {
    U32 v;
    Flags() {}
    Flags(unsigned x) : v(x) {}
    Flags(const Flags& o) : v(o.v) {}
    Flags operator~() const { Flags r(~v); return r; }
    void operator|=(const Flags& o) { v |= o.v; }
    void operator&=(const Flags& o) { v &= o.v; }
};
struct Model { char pad0[0x104]; U32 flags; };
// Object base: vptr at +0x30.
struct ObjBase {
    char pad0[0x10]; Flags flags; char pad14[0x1c];
    VS8(a) VS3(a2) virtual void Hide(int);
    VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS5(h)
    virtual void InitLogJam(); virtual void InitRr2(); virtual void InitRr3();
};
struct Exploder : ObjBase {
    char pad34[0x4c]; GP(Model) model; char pad84[0xa4]; S32 f128; char pad12c[8]; Flags f134; char pad138[0x5c];
    char handle[0x24]; char name[0x44]; S32 kind; char pad200[0x64]; S32 custom; char pad268[0x188];
    S32 f3f0; char pad3f4[0x10c]; S32 f500; char pad504[0x30]; F32 f534; char pad538[0x94];
    char baseName[0x32], baseEmitter[0x32], pieceEmitter[0x32], soundName[0x32], respawnSoundName[0x32], partfxName[0x32];
    S32 subType, pinata, bush, f704, f708, f70c, f710, f714, f718, f71c, f720, f724, f728, f72c, f730, f734, f738, f73c;
    S32 f740, f744, f748, f74c, f750, f754, f758, f75c, f760, f764; char pad768[0x20]; F32 f788, f78c, f790, f794;
    S32 f798, f79c; F32 f7a0, f7a4; S32 f7a8; GP(void) pieces; S32 f7b0, hits;
    int Known() const
    {
        int known = 0;
        if (custom || kind == 0xba || kind == 0xbb || kind == 0x41 || kind == 0xd3 || kind == 0xd4 || kind == 0xd5) known = 1;
        return known;
    }
};
struct SpawnType { char name[0x34]; S32 id; };
struct World { S32 f0, level; };
struct Game { char pad0[0x3a0]; GP(World) world; };
extern "C" {
extern char gEvents[];              // message hub
extern char gAttrReader[];              // level settings
extern SpawnType lbl_803A0558[];         // spawn types, ends at id -1
extern char lbl_803A0718[], lbl_803A0724[], lbl_803A0730[], lbl_803A0740[], lbl_803A0750[], lbl_803A075C[], lbl_803A0768[];
extern char lbl_803A0778[], lbl_803A0790[], lbl_803A07A0[];
extern char lbl_80405008[4], lbl_80405014[4], lbl_80405020[4], lbl_80405024[5], lbl_80405030[4], lbl_80405034[5], lbl_80405040[8], lbl_80405048[4], lbl_8040504C[5];
extern GP(Game) gWorld;
extern Flags lbl_80405BDC, lbl_80405C04;
extern Flags lbl_80405C0C;
extern const S32 lbl_80407070;
void CEventDispatcher_Register(char*, char*, int);
int fn_801E4564(Exploder*);
void fn_801E3D78(Exploder*, int);
void fn_801E1DFC(char*);
void AttribReader_BeginSection(char*, const char*);
char* Attr_ReadString(char*, const char*, const char*);        // setting string
float Attr_ReadFloat(char*, const char*, const char*);        // setting float
int Attr_ReadInt(char*, const char*, const char*);          // setting int
int strcasecmp(const char*, const char*);                 // strcmp
int fn_80207D58(Exploder*, const char*, int);
void fn_80092600(Exploder*);
int AnimScript__LoadActorThread(Model*, const char*, int);
void fn_80204A04(Exploder*);
void* memset(void*, int, unsigned);
char* strcpy(char*, const char*);                     // strcpy
int ActorTypeIdFromName(char*);
void fn_8008BA90(char*, GP(void)*);
void fn_8008BBC0(char*, GP(void)*);
}
#define STR(k) Attr_ReadString(gAttrReader, k, k)
#define INT(k) Attr_ReadInt(gAttrReader, k, k)
#define FLT(k) Attr_ReadFloat(gAttrReader, k, k)
#define SET_ON(m, k) { int v = INT(k); if (v == 1 || v == 0x7fffffff) m = 1; else m = 0; }

// Setup of a breakable object, either from its "exploder_info" settings (custom) or with the built-in values of the
// known kinds: behaviour flags, names of the base, pieces, emitters and sounds, then the list of its pieces.
extern "C" int fn_80089A88(Exploder* o)
{
    char* base = 0;
    char* baseFx = 0;
    char* pieceFx = 0;
    char* sound = 0;
    char* respawnSound = 0;
    char* respawnFx = 0;
    CEventDispatcher_Register(gEvents, o->handle, 0x20000);
    if (!fn_801E4564(o)) return 0;
    o->f128 = lbl_80407070;
    o->flags &= ~lbl_80405BDC;
    fn_801E3D78(o, 1);
    o->f75c = 0;
    o->f790 = 0.0f;
    o->flags |= lbl_80405C04;
    o->f134 = lbl_80405C0C;
    o->f3f0 = 3;
    if (!o->Known()) return 0;
    if (o->custom) {
        o->hits = 1;
        fn_801E1DFC(gAttrReader);
        AttribReader_BeginSection(gAttrReader, "exploder_info");
        sound = STR("sound_name");
        base = STR("base_piece");
        baseFx = STR("base_emitter");
        pieceFx = STR("piece_emitter");
        o->f760 = INT("Pieces_Collide") == 1;
        o->f764 = INT("Pieces_Apply_Lighting") == 1;
        o->f744 = INT("bUseAsPieceEffect") == 1;
        char* s = STR("sub_type");
        o->subType = 0;
        if (s) {
            if (strcasecmp(s, "RR1 - Log Jam A") == 0) {
                o->subType = 1;
                fn_80207D58(o, "Slow", 1);
                o->InitLogJam();
            } else if (strcasecmp(s, "RR1 - Log Jam B") == 0) {
                o->subType = 2;
                fn_80207D58(o, "Sand", 1);
                o->InitLogJam();
            } else if (strcasecmp(s, "RR2 - Breakable A") == 0) {
                o->subType = 3;
                fn_80207D58(o, "Sand", 1);
                o->InitRr2();
            } else if (strcasecmp(s, "RR2 - Breakable B") == 0) {
                o->subType = 4;
                fn_80207D58(o, "Sand", 1);
                o->InitRr2();
            } else if (strcasecmp(s, "RR3 - Breakable A") == 0) {
                o->subType = 5;
                fn_80207D58(o, "Sand", 1);
                o->InitRr3();
            } else if (strcasecmp(s, "RR3 - Breakable B") == 0) {
                o->subType = 6;
                fn_80207D58(o, "Sand", 1);
                o->InitRr3();
            } else if (strcasecmp(s, "AnmlTmpl - Natural Bridge") == 0) {
                o->subType = 7;
            } else if (strcasecmp(s, "RiftKill - Breakable") == 0) {
                o->subType = 8;
            }
        }
        o->f704 = INT("splash_damage") == 1;
        if (o->f704) {
            o->f788 = FLT("exploder_splash_radius");
            o->f78c = FLT("exploder_splash_damage");
        }
        o->f718 = INT("Emubreaks") == 1;
        SET_ON(o->f708, "Rhinobreaks")
        SET_ON(o->f70c, "Catapultbreaks")
        SET_ON(o->f710, "CatapultStoneBreaks")
        SET_ON(o->f714, "Boarbreaks")
        if (INT("LandingBreaks") == 1) o->f73c = 1;
        int special = INT("SpecialAttacks");
        if (special == 1 || special == 0x7fffffff) {
            o->f740 = 1;
            o->f750 = INT("SpecialAttackType");
            o->f748 = INT("hits_to_break");
            if (o->f748 == 0x7fffffff) o->f748 = 1;
        } else {
            o->f740 = 0;
            o->f750 = -1;
        }
        if (INT("MovesInWorld") == 1) fn_80092600(o);
        o->f71c = INT("Thronebreaks") == 1;
        o->f720 = INT("Riftbreaks") == 1;
        o->f728 = INT("ProjectileBreaks") == 1;
        if (o->f728) o->f72c = INT("AcornBreaks") == 1;
        o->f724 = INT("MeleeBreaks") == 1;
        if (o->f724) {
            o->f748 = INT("hits_to_break");
            if (o->f748 < 1 || o->f748 > 10) o->f748 = 1;
        }
        o->f738 = INT("Avatarbreaks") == 1;
        if (INT("ExploderBreaks") == 0) {
            o->f730 = 0;
        } else {
            o->f730 = 1;
            o->f734 = 1;
            if (INT("TakGrenadeBreaks") == 0) o->f734 = 0;
        }
        o->pinata = INT("Pinata") == 1;
        if (o->pinata) {
            o->f724 = 1;
            o->hits = INT("pinata_number_of_hits");
        } else if (!o->f728) {
            o->hits = 1;
        }
        o->bush = INT("AlchemyBush") == 1;
        if (o->bush) {
            o->f724 = 1;
            o->hits = INT("bush_number_of_hits");
            AnimScript__LoadActorThread(o->model, "environ\\pickups\\AlchemyBush.adb", 0);
            fn_80204A04(o);
        } else if (!o->f728) {
            o->hits = 1;
        }
        o->f794 = FLT("piece_life_time");
        if (o->f794 < 0.1f || o->f794 > 10.0f) o->f794 = 1.0f;
        o->f754 = INT("spawn") == 1;
        if (o->f754) {
            char* type = STR("spawn_type");
            int i;
            for (i = 0; lbl_803A0558[i].id != -1 && strcasecmp(lbl_803A0558[i].name, type); i++) {}
            o->f758 = lbl_803A0558[i].id;
            if (o->f758 == -1) o->f754 = 0;
        }
        o->f798 = INT("respawn") == 1;
        if (o->f798) {
            o->f7a0 = FLT("fRespawnTime");
            respawnFx = STR("respawn_partfx");
            respawnSound = STR("respawn_sound_name");
            o->f7a4 = 0.0f;
            o->f79c = 0;
            o->f7a8 = 0;
        }
    } else {
        switch (o->kind) {
        case 0xba:
            base = lbl_803A0718;
            baseFx = lbl_803A0724;
            if (gWorld->world->level == 6) baseFx = lbl_803A0740;
            sound = lbl_803A0730;
            pieceFx = lbl_80405008;
            o->f788 = 5.0f;
            o->f78c = 0.2f;
            o->f704 = 1;
            o->f724 = 1;
            o->f71c = 1;
            o->f728 = 1;
            o->f708 = 1;
            o->f714 = 1;
            o->f760 = 1;
            o->f764 = 1;
            o->f730 = 1;
            o->f734 = 1;
            o->f720 = 1;
            o->f73c = 1;
            o->f740 = 1;
            o->f70c = 1;
            o->f710 = 1;
            fn_80092600(o);
            break;
        case 0xbb:
            base = lbl_803A0750;
            baseFx = lbl_803A075C;
            sound = lbl_803A0768;
            pieceFx = lbl_80405014;
            o->f788 = 5.0f;
            o->f78c = 0.2f;
            o->f704 = 1;
            o->f724 = 1;
            o->f71c = 1;
            o->f728 = 1;
            o->f708 = 1;
            o->f714 = 1;
            o->f760 = 1;
            o->f764 = 1;
            o->f730 = 1;
            o->f734 = 1;
            o->f720 = 0;
            o->f73c = 0;
            o->f740 = 1;
            o->f70c = 1;
            o->f710 = 1;
            fn_80092600(o);
            break;
        case 0x41:
            o->f500 = 0;
            o->model->flags &= ~0x10000000;
            o->f534 = 0.0f;
            fn_80092600(o);
            break;
        case 0xd3:
            base = 0;
            baseFx = lbl_803A0778;
            pieceFx = lbl_80405020;
            sound = lbl_80405024;
            o->f788 = 5.0f;
            o->f78c = 0.2f;
            o->f794 = 8.5f;
            o->f704 = 0;
            o->f724 = 1;
            o->f71c = 1;
            o->f728 = 1;
            o->f708 = 1;
            o->f714 = 1;
            o->f760 = 1;
            o->f764 = 1;
            o->f730 = 1;
            o->f734 = 1;
            o->f720 = 1;
            o->f73c = 1;
            o->f740 = 1;
            o->f748 = 0;
            o->f70c = 1;
            o->f710 = 1;
            o->Hide(1);
            break;
        case 0xd4:
            base = 0;
            baseFx = lbl_803A0790;
            pieceFx = lbl_80405030;
            sound = lbl_80405034;
            o->f788 = 5.0f;
            o->f78c = 0.2f;
            o->f794 = 2.5f;
            o->f704 = 0;
            o->f724 = 1;
            o->f71c = 1;
            o->f728 = 1;
            o->f708 = 1;
            o->f714 = 1;
            o->f760 = 1;
            o->f764 = 1;
            o->f730 = 1;
            o->f734 = 1;
            o->f720 = 1;
            o->f73c = 1;
            o->f740 = 1;
            o->f748 = 0;
            o->f70c = 1;
            o->f710 = 1;
            o->Hide(1);
            break;
        case 0xd5:
            base = lbl_80405040;
            baseFx = lbl_803A07A0;
            pieceFx = lbl_80405048;
            sound = lbl_8040504C;
            o->f788 = 5.0f;
            o->f78c = 0.2f;
            o->f704 = 0;
            o->f724 = 1;
            o->f71c = 1;
            o->f728 = 1;
            o->f708 = 1;
            o->f714 = 1;
            o->f760 = 1;
            o->f764 = 1;
            o->f730 = 1;
            o->f734 = 1;
            o->f720 = 1;
            o->f73c = 1;
            o->f740 = 1;
            o->f748 = 0;
            o->f794 = 2.5f;
            o->f70c = 1;
            o->f710 = 1;
            o->Hide(1);
            break;
        default:
            return 0;
        }
    }
    memset(o->baseName, 0, sizeof(o->baseName));
    memset(o->baseEmitter, 0, sizeof(o->baseEmitter));
    memset(o->pieceEmitter, 0, sizeof(o->pieceEmitter));
    memset(o->soundName, 0, sizeof(o->soundName));
    memset(o->respawnSoundName, 0, sizeof(o->respawnSoundName));
    memset(o->partfxName, 0, sizeof(o->partfxName));
    if (base) strcpy(o->baseName, base);
    if (sound) strcpy(o->soundName, sound);
    if (baseFx) strcpy(o->baseEmitter, baseFx);
    if (pieceFx) strcpy(o->pieceEmitter, pieceFx);
    if (respawnFx) strcpy(o->partfxName, respawnFx);
    if (respawnSound) strcpy(o->respawnSoundName, respawnSound);
    if (ActorTypeIdFromName(o->name) != 0xc3) fn_8008BA90(o->baseName, &o->pieces);
    else fn_8008BBC0(o->baseName, &o->pieces);
    if (!o->f740 && !o->f724 && !o->f728 && !o->f730 && !o->f710) o->flags.v |= 0x400;
    return 1;
}
