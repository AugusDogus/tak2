#include "port/types.h"
// ppcdiff-sweep: poke=0x92600004 PPC_POKE=a1+0x3a0=0x92600000,0x80404EDC=0x92300000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0
// ppcdiff-run: PPC_ARGS=a1=1
// ppcdiff-run: PPC_ARGS=a1=2
struct Cfg { char pad[0x10]; S32 lang; };
struct WorldDef { S32 id; GP(char) name; char pad8[0x1c - 8]; S32 music; U32 flags; char pad24[0x34 - 0x24]; };
struct LevelInfo { S32 pad0; S32 world; };
struct Game { char pad[0x3a0]; GP(LevelInfo) info; char pad3a4[0x38fc - 0x3a4]; S32 player; };
struct Settings { char pad[0xf0]; S32 lowmem; char padf4[0x15c - 0xf4]; char phase[4]; };
extern "C" {
extern Cfg lbl_803D53E4;                 // resource config
extern WorldDef lbl_80399440[];          // level table
extern GP(Settings) lbl_80404EDC;
extern GP(Game) lbl_80404F64;
extern GP(void) lbl_80406424;
extern GP(void) lbl_80406428;
extern GP(void) lbl_8040642C;
extern GP(void) lbl_80406440;
extern GP(void) lbl_80406444;
int fn_801CB92C(Cfg*, const char*, int, int);     // load a config section
void* fn_80273AA0(const char*, int, int);         // load a resource
int fn_801BFD8C(const char*, int, int);           // load a sound bank
int fn_80054FD4(char*, const char*);
void fn_8004F34C(const char*);
void fn_80088748(int, int, int);
void fn_8006E1BC(void);
void fn_8006E2B4(void);
void fn_8006E334(void);
void fn_8006E3B4(void);
void fn_8006E434(void);
void fn_8006E4D4(void);
void fn_8006E5EC(void);
}
#define C(n) fn_801CB92C(&lbl_803D53E4, n, 0, 0)
#define R(n) fn_80273AA0(n, 0, 0)
#define B(n) fn_801BFD8C(n, 0, 0)
#define LV g->info->world

// Level resource preload: the common config sections, then per level the level's config sections,
// resources and sound banks; keeps a few loaded resources in globals (lbl_80406424.. lbl_80406444).
extern "C" void fn_8006E660(Game* g)
{
    fn_80054FD4(lbl_80404EDC->phase, "phase");
    if (LV != 0x1b && LV != 0x19 && LV != 0x1a) {
        C("SpawnFeather");
        C("BlueFeather");
        C("PurpleFeather");
        C("YellowFeather");
    }
    switch (LV) {
    case 0x1:
        C("ALCMY_Animal");
        C("ALCMY_Vegetable");
        C("ALCMY_Mineral");
        R("environ\\pickups\\ALCMY_Animal.mdb");
        R("environ\\pickups\\ALCMY_Animal.sdb");
        break;
    case 0x14:
        C("MiniDreamMana");
    case 0x2d:
    case 0x31:
        C("frog");
        R("environ\\frog\\frog.mdb");
        R("players\\dave\\frogTak.sdb");
        C("boar");
        R("environ\\boar\\boar.mdb");
        R("players\\dave\\boarTak.sdb");
        C("needlz");
        C("pinz");
        B("var\\nefeath.var");
        B("var\\pihair1.var");
        B("var\\pihair2.var");
        B("var\\pihair3.var");
        B("var\\pihair4.var");
        B("var\\pihair5.var");
        R("environ\\levelspecific\\modelanim.adb");
        R("environ\\levelspecific\\modelanim.mdb");
        C("bear");
        R("environ\\bear\\bear.mdb");
        R("players\\dave\\bearTak.sdb");
        C("squirrel");
        R("environ\\squirrel\\squirrel.mdb");
        R("players\\dave\\squirrelTak.sdb");
        break;
    case 0xf:
        C("bear");
        R("environ\\bear\\bear.mdb");
        R("players\\dave\\bearTak.sdb");
        C("squirrel");
        R("environ\\squirrel\\squirrel.mdb");
        R("players\\dave\\squirrelTak.sdb");
        fn_8006E1BC();
        fn_8006E2B4();
        fn_8006E3B4();
        fn_8006E434();
        C("buirrel");
        C("propflora");
        C("propfauna");
        break;
    case 0x11:
        C("frog");
        R("environ\\frog\\frog.mdb");
        R("players\\dave\\frogTak.sdb");
        C("boar");
        R("environ\\boar\\boar.mdb");
        R("players\\dave\\boarTak.sdb");
        C("propfauna");
        C("propflora");
        C("MiniDreamMana");
        break;
    case 0x1f:
        C("HeadShrinker");
        break;
    case 0x28:
        C("squirrel");
        R("environ\\squirrel\\squirrel.mdb");
        R("players\\dave\\squirrelTak.sdb");
        break;
    }
    switch (LV) {
    case 0x1f:
        lbl_80406424 = R("fluff\\gcCtrl_BalloonHeadShowdown.dbl");
        break;
    case 0x22:
        lbl_80406424 = R("fluff\\gcCtrl_FrogDerby.dbl");
        break;
    case 0x2:
    case 0x26:
    case 0x27:
        lbl_80406424 = R("fluff\\gcCtrl_BarrelBlitz.dbl");
        break;
    case 0x19:
    case 0x1a:
    case 0x1b:
        lbl_80406424 = R("fluff\\gcCtrl_SnowboardRace.dbl");
        break;
    case 0x9:
    case 0x25:
        lbl_80406424 = R("fluff\\gcCtrl_CatapultChaos.dbl");
        break;
    case 0x21:
        lbl_80406424 = R("fluff\\gcCtrl_ChuckinChickens.dbl");
        break;
    case 0x1d:
        lbl_80406424 = R("fluff\\gcCtrl_DartTombDodgem.dbl");
        break;
    case 0x1c:
    case 0x28:
    case 0x29:
        lbl_80406424 = R("fluff\\gcCtrl_FleaFlyer.dbl");
        break;
    case 0x1e:
    case 0x20:
    case 0x23:
    case 0x24:
        lbl_80406424 = R("fluff\\gcCtrl_GloomleafArena.dbl");
        break;
    case 0x18:
        lbl_80406424 = R("fluff\\gcCtrl_Phoenix.dbl");
        break;
    case 0x8:
        lbl_80406424 = R("fluff\\gcCtrl_SilverfinRiver.dbl");
        break;
    case 0x15:
        lbl_80406424 = R("fluff\\gcCtrl_RiftRiver.dbl");
        break;
    case 0x17:
        lbl_80406424 = R("fluff\\gcCtrl_Final.dbl");
        break;
    }
    B("var\\NapalmBlob.var");
    R("environ\\stink\\stink.adb");
    R("environ\\bees\\bees.adb");
    C("cube");
    if (LV != 0x1b && LV != 0x19 && LV != 0x1a && LV != 0x26 && LV != 0x27 && LV != 0xf) {
        fn_8006E1BC();
        fn_8006E434();
        fn_8006E4D4();
    }
    if ((LV >= 0x18 && LV <= 0x29) || LV == 0x9 || LV == 0x2 || LV == 0x8 || LV == 0x15 || LV == 0x17) {
        lbl_80406428 = R("fluff\\dinkymenus_GCN.dbl");
        C("dinkygood");
        C("dinkybad");
    }
    if ((lbl_80399440[LV].flags & 0x80) && lbl_80404F64->info->world != 0x2a)
        lbl_8040642C = R("worlds\\d_phnx\\meters.dbl");
    switch (LV) {
    case 0x2b:
    case 0x2c:
    case 0x2d:
    case 0x2f:
    case 0x31:
        break;
    case 0x2e:
        R("worlds\\d_phnx\\meters.dbl");
        fn_8006E3B4();
        fn_8006E334();
        break;
    case 0x1c:
        lbl_80406444 = R("worlds\\d_phnx\\meters.dbl");
        fn_8006E5EC();
    case 0x1d:
        lbl_80406440 = R("worlds\\d_phnx\\meters.dbl");
        break;
    case 0x21:
        C("chicken");
        R("environ\\chicken\\chicken.mdb");
        R("environ\\chicken\\chicken.sdb");
        R("environ\\chicken\\chickenProjectile.adb");
        lbl_80406444 = R("worlds\\d_phnx\\meters.dbl");
        break;
    case 0x24:
        fn_8006E1BC();
        fn_8006E2B4();
        C("tikimenshaman");
        C("tikimenwarrior");
        R("Environ\\tikimen\\tikimenshaman.sdb");
        R("Environ\\tikimen\\tikimenshaman.mdb");
        R("Environ\\tikimen\\tikimenwarrior.sdb");
        R("Environ\\tikimen\\tikimenwarrior.mdb");
        C("feather");
        C("ManaMania");
        C("nightmarespider");
        R("environ\\nightmare\\nightmarespider.mdb");
        R("environ\\nightmare\\nightmarespider.sdb");
        break;
    case 0x20:
        R("worlds\\d_phnx\\meters.dbl");
        break;
    case 0xc:
        fn_8006E3B4();
        R("environ\\guardian\\GrdBrkBlock.adb");
        R("environ\\nightmare\\impprojectile.adb");
        R("environ\\nightmare\\nightmareimpfall.adb");
        R("Environ\\guardian\\guardian.adb");
        R("Environ\\guardian\\guardianStage1.adb");
        R("Environ\\guardian\\guardianStage2.adb");
        R("Environ\\guardian\\guardianStage3.adb");
        R("Environ\\guardian\\guardian.sdb");
        R("Environ\\guardian\\guardian.mdb");
        C("guardian");
        C("princess");
        C("MovingDreamMana");
        C("propHelmArm");
        C("propJB");
        C("propJibolba");
        C("propbolas");
        C("propDreamstaff");
        C("TlalocSheep");
        C("Pinz");
        C("Needlz");
        B("var\\sheeptail.var");
        B("var\\nefeath.var");
        B("var\\pihair1.var");
        B("var\\pihair2.var");
        B("var\\pihair3.var");
        B("var\\pihair4.var");
        B("var\\pihair5.var");
        R("players\\dave\\JB.dbl");
        break;
    case 0x17:
        C("PropNightmareStaff");
        C("PropDreamStaff");
        C("PropDreamShaker");
        C("Guardian");
        C("PropTlalocArm");
        R("worlds\\d_phnx\\meters.dbl");
        R("players\\dave\\guardianTak.sdb");
        R("players\\dave\\Tak.dbl");
        R("players\\dave\\TakGuardian.dbl");
        R("players\\dave\\tlaloc.dbl");
        R("players\\dave\\deadjuju.dbl");
        R("players\\dave\\lok.dbl");
        R("players\\dave\\jibolba.dbl");
        R("Environ\\tlaloc\\tlaloc.adb");
        R("Environ\\tlaloc\\tlshield.adb");
        R("Environ\\tlaloc\\tlaloc.sdb");
        R("Environ\\tlaloc\\tlalocAsTak.adb");
        R("Environ\\tlaloc\\tlalocAsFriend.adb");
        R("Environ\\tlaloc\\idlebody.adb");
        R("Environ\\tlaloc\\idlebody.sdb");
        R("players\\dave\\jujuTak.sdb");
        R("players\\dave\\tlalocTak.sdb");
        R("players\\dave\\jibolbaTak.sdb");
        R("players\\dave\\lokTak.sdb");
        R("players\\dave\\dave.dbl");
        fn_8006E3B4();
        fn_8006E2B4();
        fn_8006E334();
        C("nightmarespider");
        R("environ\\nightmare\\nightmarespider.mdb");
        R("environ\\nightmare\\nightmarespider.sdb");
        break;
    case 0x19:
    case 0x1a:
    case 0x1b:
        lbl_80406440 = R("worlds\\d_phnx\\meters.dbl");
        fn_8004F34C("fluff\\snowsprites_GCN.dbl");
        break;
    case 0xa:
        fn_8006E5EC();
        C("propjibolba");
        C("propJBIntercom");
    case 0xb:
        C("tikimenwarrior");
        R("Environ\\tikimen\\tikimenwarrior.sdb");
        R("Environ\\tikimen\\tikimenwarrior.mdb");
        break;
    case 0x1e:
    case 0x22:
    case 0x25:
        lbl_80406440 = R("worlds\\d_phnx\\meters.dbl");
        break;
    case 0x18:
        C("sunsprite");
        R("environ\\sunsprite\\sunsprite.adb");
        C("phoenix");
        if (!lbl_80404EDC->lowmem) {
            C("needlz");
            C("pinz");
            B("var\\nefeath.var");
            B("var\\pihair1.var");
            B("var\\pihair2.var");
            B("var\\pihair3.var");
            B("var\\pihair4.var");
            B("var\\pihair5.var");
            R("Environ\\needlz\\needlzDinkP.adb");
            R("Environ\\needlz\\needlz.mdb");
            R("Environ\\needlz\\needlz.sdb");
            R("Environ\\pinz\\pinzDinkP.adb");
            R("Environ\\pinz\\pinz.mdb");
            R("Environ\\pinz\\pinz.sdb");
        }
        B("var\\phtailmid.var");
        B("var\\phtailleft.var");
        B("var\\phtailright.var");
        R("Environ\\phoenix\\phoenix.adb");
        R("Environ\\phoenix\\phoenix.sdb");
        R("Environ\\phoenix\\phoenix.mdb");
        R("worlds\\d_phnx\\meters.dbl");
        lbl_80406444 = R("worlds\\d_phnx\\meters.dbl");
        break;
    case 0x23:
        R("worlds\\d_phnx\\meters.dbl");
        break;
    case 0xe:
        C("needlz");
        C("pinz");
        B("var\\nefeath.var");
        B("var\\pihair1.var");
        B("var\\pihair2.var");
        B("var\\pihair3.var");
        B("var\\pihair4.var");
        B("var\\pihair5.var");
        R("Environ\\needlz\\NeedlzAnmlTmpl1.adb");
        R("Environ\\needlz\\needlz.adb");
        R("Environ\\needlz\\needlz.mdb");
        R("Environ\\needlz\\needlz.sdb");
        R("Environ\\pinz\\PinzAnmlTmpl1.adb");
        R("Environ\\pinz\\pinz.adb");
        R("Environ\\pinz\\pinz.mdb");
        R("Environ\\pinz\\pinz.sdb");
        C("MiniDreamMana");
        break;
    case 0x10:
    case 0x30:
        C("propdeadjuju");
        C("proplok");
    case 0x12:
    case 0x13:
        fn_8006E5EC();
        C("big_cone");
        C("small_cone");
        C("MiniDreamMana");
        break;
    case 0x16:
        C("propnightmarestaff");
        C("propwavyrope");
        C("propjibstaff");
        C("tlalocsheep");
        C("propdeadjuju");
        C("needlz");
        C("pinz");
        R("Players\\Dave\\Jibolba.DBL");
        R("Players\\Dave\\Lok.DBL");
        B("var\\sheeptail.var");
        B("var\\nefeath.var");
        B("var\\pihair1.var");
        B("var\\pihair2.var");
        B("var\\pihair3.var");
        B("var\\pihair4.var");
        B("var\\pihair5.var");
        R("Environ\\needlz\\needlzbossstage1.adb");
        R("Environ\\needlz\\needlzbossstage2.adb");
        R("Environ\\needlz\\needlzbossstage3.adb");
        R("Environ\\needlz\\needlzbossstage4.adb");
        R("Environ\\needlz\\needlzdummy.adb");
        R("Environ\\needlz\\needlz.mdb");
        R("Environ\\needlz\\needlz.sdb");
        R("Environ\\pinz\\pinzbossstage1.adb");
        R("Environ\\pinz\\pinzbossstage2.adb");
        R("Environ\\pinz\\pinzbossstage3.adb");
        R("Environ\\pinz\\pinzbossstage4.adb");
        R("Environ\\pinz\\pinzdummy.adb");
        R("Environ\\pinz\\pinz.mdb");
        R("Environ\\pinz\\pinz.sdb");
        fn_8006E3B4();
        fn_8006E2B4();
        fn_8006E334();
        C("nightmarespawner");
        R("environ\\nightmare\\nightmarespawner.mdb");
        R("environ\\nightmare\\nightmarespawner.sdb");
        C("nightmarespider");
        R("environ\\nightmare\\nightmarespider.mdb");
        R("environ\\nightmare\\nightmarespider.sdb");
        C("NightmareSpiderAng");
        R("Environ\\Nightmare\\NightmareSpiderAng.sdb");
        R("Environ\\Nightmare\\NightmareSpiderAng.mdb");
        R("Environ\\Nightmare\\NightmareSpiderAng.adb");
        break;
    case 0x1:
        C("explodingrockslide");
        R("Environ\\LevelSpecific\\explodingrockslide.mdb");
        R("Environ\\LevelSpecific\\explodingrockslide.adb");
        C("PropHoneyGlob");
        C("PropBarrel");
        C("PropCandy");
        C("PropPowder");
        C("PropRopeCine");
        C("PropLolliePop");
        C("PropGrapeCandy");
        C("PropLok");
        C("PropNuttySputty");
        C("PropMarshMellowSupreme");
        C("PropFish");
        C("PropCandy1");
        C("PropCandy2");
        C("PropCandy3");
        C("PropCandy4");
        C("PropSandals");
        break;
    case 0x4:
        C("PropMindJuju");
        C("PropLok");
        C("PropBambooStick");
        C("PropBolaHeads");
        C("ExplodingBarrel");
        C("PropBeam");
        C("PropBoard");
        C("PropRailing");
        B("var\\MBeard.var");
        B("var\\MTail.var");
        break;
    case 0x6:
        C("PropDeadJuju");
        C("PropSpear");
        break;
    case 0x7:
        fn_8006E5EC();
        C("PropCagedJuju");
        C("PropLok");
        C("PropElevator");
        C("PropCrate");
        C("Prop_Key");
        C("PropCavewall");
        C("PropWoodyBridgeXL");
        break;
    case 0x2:
        C("JibolbaFlea");
    case 0x26:
        C("RR1_FloaterA");
        C("RR1_FloaterADark");
        C("RR1_FloaterB");
        C("RR1_FloaterBDark");
        C("RR1_FloaterC");
        C("RR1_FloaterCDark");
        break;
    case 0x8:
    case 0x27:
        if (LV == 0x27) {
            lbl_80406440 = R("worlds\\d_phnx\\meters.dbl");
        } else {
            C("PropLok");
            C("PropJibolba");
            C("JibolbaFlea");
            C("PropDeadJuju");
            C("PropKayak");
            C("PropSpear");
            C("PropHoofs");
        }
        C("RR2_FloaterA");
        C("RR2_FloaterADark");
        C("RR2_FloaterB");
        C("RR2_FloaterBDark");
        C("RR2_FloaterC");
        C("RR2_FloaterCDark");
        C("GolumGruntKayak");
        R("environ\\Woody\\RiverRunWoody.mdb");
        R("environ\\Woody\\RiverRunWoody.sdb");
        R("environ\\Woody\\RiverRunWoody.adb");
        B("var\\RiverRunWoodies.var");
        break;
    case 0x15:
        C("RR3_FloaterA");
        C("RR3_FloaterADark");
        C("RR3_FloaterB");
        C("RR3_FloaterBDark");
        C("RR3_FloaterC");
        C("RR3_FloaterCDark");
        C("big_cone");
        C("small_cone");
        break;
    case 0x0:
        C("PinzDummyWood");
        C("NeedlzDummyWood");
        C("DreamStaff");
        C("Guardian");
        C("Princess");
    case 0x3:
    case 0x5:
        fn_8006E3B4();
        fn_8006E334();
        fn_8006E2B4();
        C("NightmareAngler");
        R("Environ\\Nightmare\\NightmareAngler.sdb");
        R("Environ\\Nightmare\\NightmareAngler.mdb");
        R("Environ\\Nightmare\\NightmareAngler.adb");
        break;
    case 0x9:
        C("MiniDreamMana");
        break;
    case 0x2a:
        R("Players\\Dave\\DinkyJuju.DBL");
        R("Players\\Dave\\dave2.dbl");
        R("Players\\Dave\\jb.dbl");
        R("Players\\Dave\\Jibolba.DBL");
        R("Players\\Dave\\Lok.DBL");
        R("Players\\Dave\\flora.DBL");
        R("Players\\Dave\\fauna.DBL");
        R("Players\\Dave\\deadjuju.DBL");
        R("Players\\Dave\\tlaloc.DBL");
        break;
    case 0xd:
        C("propmoonjuju");
        C("propmoonjujuadd");
        break;
    }
    if (lbl_80399440[LV].flags & 0x400) {
        R("Environ\\catapult\\catapult.adb");
        R("Environ\\catapult\\catapult.sdb");
        R("Environ\\catapult\\catapult.mdb");
        C("catapult");
        B("tables\\WhlType.tbl");
        B("tables\\WhlSurf.tbd");
        B("var\\catapult.var");
        fn_8004F34C("fluff\\catapultsprites.dbl");
    }
    if ((lbl_80399440[LV].flags & 0x80) && lbl_80404F64->info->world != 0x2a)
        R("worlds\\d_phnx\\meters.dbl");
    fn_80088748(g->player, LV, 0);
    if (LV >= 0xe && LV <= 0x17) {
        C("SpiritEagle");
        R("environ\\spiriteagle\\spiriteagle.mdb");
        R("environ\\spiriteagle\\spiriteagle.sdb");
        R("environ\\spiriteagle\\spiriteagle.adb");
    }
}
