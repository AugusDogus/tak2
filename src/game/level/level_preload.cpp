// Loads the models and databases that each level needs before its actors are made.
#include "game/functions.h"
#include "game/files.h"
#include "game/level.h"
#include "game/world.h"

extern "C" {
// Texture databases for the displays of the mini games.
extern GP(void) gControllerTextures;           // pictures of the controls
extern GP(void) gDinkyMenuTextures;           // dinkymenus_GCN.dbl
extern GP(void) gDinkyHudTextures;           // meters.dbl, for the display of every mini game
extern GP(void) gProgressMeterTextures;           // meters.dbl, for DinkyProgressMeters
extern GP(void) gSplitScreenBorderTextures;           // meters.dbl, for DinkySplitScreenBorder
}

// Macros, because inline functions change the order in which the two addresses are loaded.
#define LoadModel(name) LoadModelDBL(&gDataPath, name, 0, 0)
#define LoadDatabase(file) ((void*)dblLoad(file, 0, 0))
// Keeps the file in memory for the code that opens it later.
#define LoadFile(file) File__OpenRegistered(file, 0, 0)

// Tiki men: grunts.
extern "C" void Preload__TikimenGrunt() {
    LoadModel("tikimengrunt");
    LoadDatabase("Environ\\tikimen\\tikimengrunt.sdb");
    LoadDatabase("Environ\\tikimen\\tikimengrunt.mdb");
    LoadModel("tikimengrunt_head");
    LoadModel("tikimengrunt_mouth");
    LoadModel("tikimengrunt_pelvis");
    LoadModel("tikimengrunt_club");
    LoadModel("tikimengrunt_shield");
    LoadModel("MiniSpawnFeather");
}

// Nightmare stalkers.
extern "C" void Preload__NightmareStalker() {
    LoadModel("nightmarestalker");
    LoadDatabase("environ\\nightmare\\nightmarestalker.mdb");
    LoadDatabase("environ\\nightmare\\nightmarestalker.sdb");
    LoadModel("MiniDreamMana");
}

// Nightmare puffers.
extern "C" void Preload__NightmarePuffer() {
    LoadModel("nightmarepuffer");
    LoadDatabase("environ\\nightmare\\nightmarepuffer.mdb");
    LoadDatabase("environ\\nightmare\\nightmarepuffer.sdb");
    LoadModel("MiniDreamMana");
}

// Nightmare imps.
extern "C" void Preload__NightmareImp() {
    LoadModel("nightmareimp");
    LoadDatabase("environ\\nightmare\\nightmareimp.mdb");
    LoadDatabase("environ\\nightmare\\nightmareimp.sdb");
    LoadModel("MiniDreamMana");
}

// The loose parts of the tiki men shamans.
extern "C" void Preload__TikimenShamanParts() {
    LoadModel("tikimenshaman_head_a");
    LoadModel("tikimenshaman_head_b");
    LoadModel("tikimenshaman_head_c");
    LoadModel("tikimenshaman_head_d");
    LoadModel("MiniSpawnFeather");
}

// The loose parts of the tiki men warriors.
extern "C" void Preload__TikimenWarriorParts() {
    LoadModel("tikimenwarrior_body_a");
    LoadModel("tikimenwarrior_body_b");
    LoadModel("tikimenwarrior_body_c");
    LoadModel("tikimenwarrior_handleft");
    LoadModel("tikimenwarrior_handright");
    LoadModel("tikimenwarrior_footleft_a");
    LoadModel("tikimenwarrior_footright_a");
    LoadModel("tikimenwarrior_footleft_b");
    LoadModel("tikimenwarrior_footright_b");
    LoadModel("MiniSpawnFeather");
}

// Exploding barrels.
extern "C" void Preload__ExplodingBarrel() {
    LoadModel("explodingbarrel");
    LoadDatabase("environ\\pickups\\explodingbarrel.adb");
    LoadDatabase("environ\\pickups\\explodingbarrel.mdb");
    LoadDatabase("environ\\pickups\\explodingbarrel.sdb");
}

// Everything that the level needs; also sets the texture databases above.
extern "C" void CWorld__PreloadLevel(CWorld* self) {
    CPersistentData__GetInt(&gGame->persistentData, "phase");
    if (self->setup->level != LEVEL_D_SNOWTRICK && self->setup->level != LEVEL_D_SNOW && self->setup->level != LEVEL_D_SANDAIR) {
        LoadModel("SpawnFeather");
        LoadModel("BlueFeather");
        LoadModel("PurpleFeather");
        LoadModel("YellowFeather");
    }
    switch (self->setup->level) {
    case LEVEL_ST1D1:
        LoadModel("ALCMY_Animal");
        LoadModel("ALCMY_Vegetable");
        LoadModel("ALCMY_Mineral");
        LoadDatabase("environ\\pickups\\ALCMY_Animal.mdb");
        LoadDatabase("environ\\pickups\\ALCMY_Animal.sdb");
        break;
    case LEVEL_ANMLPZZL:
        LoadModel("MiniDreamMana");
    case LEVEL_HOLODJR:
    case LEVEL_HOLOPLAY:
        LoadModel("frog");
        LoadDatabase("environ\\frog\\frog.mdb");
        LoadDatabase("players\\dave\\frogTak.sdb");
        LoadModel("boar");
        LoadDatabase("environ\\boar\\boar.mdb");
        LoadDatabase("players\\dave\\boarTak.sdb");
        LoadModel("needlz");
        LoadModel("pinz");
        LoadFile("var\\nefeath.var");
        LoadFile("var\\pihair1.var");
        LoadFile("var\\pihair2.var");
        LoadFile("var\\pihair3.var");
        LoadFile("var\\pihair4.var");
        LoadFile("var\\pihair5.var");
        LoadDatabase("environ\\levelspecific\\modelanim.adb");
        LoadDatabase("environ\\levelspecific\\modelanim.mdb");
        LoadModel("bear");
        LoadDatabase("environ\\bear\\bear.mdb");
        LoadDatabase("players\\dave\\bearTak.sdb");
        LoadModel("squirrel");
        LoadDatabase("environ\\squirrel\\squirrel.mdb");
        LoadDatabase("players\\dave\\squirrelTak.sdb");
        break;
    case LEVEL_ST2RAA:
        LoadModel("bear");
        LoadDatabase("environ\\bear\\bear.mdb");
        LoadDatabase("players\\dave\\bearTak.sdb");
        LoadModel("squirrel");
        LoadDatabase("environ\\squirrel\\squirrel.mdb");
        LoadDatabase("players\\dave\\squirrelTak.sdb");
        Preload__TikimenGrunt();
        Preload__NightmareStalker();
        Preload__NightmareImp();
        Preload__TikimenShamanParts();
        LoadModel("buirrel");
        LoadModel("propflora");
        LoadModel("propfauna");
        break;
    case LEVEL_ST2RAB:
        LoadModel("frog");
        LoadDatabase("environ\\frog\\frog.mdb");
        LoadDatabase("players\\dave\\frogTak.sdb");
        LoadModel("boar");
        LoadDatabase("environ\\boar\\boar.mdb");
        LoadDatabase("players\\dave\\boarTak.sdb");
        LoadModel("propfauna");
        LoadModel("propflora");
        LoadModel("MiniDreamMana");
        break;
    case LEVEL_D_HEAD:
        LoadModel("HeadShrinker");
        break;
    case LEVEL_D_GLIDE:
        LoadModel("squirrel");
        LoadDatabase("environ\\squirrel\\squirrel.mdb");
        LoadDatabase("players\\dave\\squirrelTak.sdb");
        break;
    }
    switch (self->setup->level) {
    case LEVEL_D_HEAD:
        gControllerTextures = LoadDatabase("fluff\\gcCtrl_BalloonHeadShowdown.dbl");
        break;
    case LEVEL_D_FROGGER:
        gControllerTextures = LoadDatabase("fluff\\gcCtrl_FrogDerby.dbl");
        break;
    case LEVEL_ST1RR1:
    case LEVEL_D_KUALIFIER:
    case LEVEL_D_KRASHKOURSE:
        gControllerTextures = LoadDatabase("fluff\\gcCtrl_BarrelBlitz.dbl");
        break;
    case LEVEL_D_SNOW:
    case LEVEL_D_SANDAIR:
    case LEVEL_D_SNOWTRICK:
        gControllerTextures = LoadDatabase("fluff\\gcCtrl_SnowboardRace.dbl");
        break;
    case LEVEL_ST1N4:
    case LEVEL_D_PULT:
        gControllerTextures = LoadDatabase("fluff\\gcCtrl_CatapultChaos.dbl");
        break;
    case LEVEL_D_SKEE:
        gControllerTextures = LoadDatabase("fluff\\gcCtrl_ChuckinChickens.dbl");
        break;
    case LEVEL_D_DART:
        gControllerTextures = LoadDatabase("fluff\\gcCtrl_DartTombDodgem.dbl");
        break;
    case LEVEL_D_VINE:
    case LEVEL_D_GLIDE:
    case LEVEL_D_FLEA:
        gControllerTextures = LoadDatabase("fluff\\gcCtrl_FleaFlyer.dbl");
        break;
    case LEVEL_D_MUMMY:
    case LEVEL_D_FRENZY:
    case LEVEL_D_TENNIS:
    case LEVEL_D_ARENA:
        gControllerTextures = LoadDatabase("fluff\\gcCtrl_GloomleafArena.dbl");
        break;
    case LEVEL_D_PHNX:
        gControllerTextures = LoadDatabase("fluff\\gcCtrl_Phoenix.dbl");
        break;
    case LEVEL_ST1RR2:
        gControllerTextures = LoadDatabase("fluff\\gcCtrl_SilverfinRiver.dbl");
        break;
    case LEVEL_ST2RR3:
        gControllerTextures = LoadDatabase("fluff\\gcCtrl_RiftRiver.dbl");
        break;
    case LEVEL_FINAL:
        gControllerTextures = LoadDatabase("fluff\\gcCtrl_Final.dbl");
        break;
    }
    LoadFile("var\\NapalmBlob.var");
    LoadDatabase("environ\\stink\\stink.adb");
    LoadDatabase("environ\\bees\\bees.adb");
    LoadModel("cube");
    if (self->setup->level != LEVEL_D_SNOWTRICK && self->setup->level != LEVEL_D_SNOW && self->setup->level != LEVEL_D_SANDAIR &&
        self->setup->level != LEVEL_D_KUALIFIER && self->setup->level != LEVEL_D_KRASHKOURSE && self->setup->level != LEVEL_ST2RAA) {
        Preload__TikimenGrunt();
        Preload__TikimenShamanParts();
        Preload__TikimenWarriorParts();
    }
    if ((self->setup->level >= LEVEL_D_PHNX && self->setup->level <= LEVEL_D_FLEA) || self->setup->level == LEVEL_ST1N4 ||
        self->setup->level == LEVEL_ST1RR1 || self->setup->level == LEVEL_ST1RR2 || self->setup->level == LEVEL_ST2RR3 ||
        self->setup->level == LEVEL_FINAL) {
        gDinkyMenuTextures = LoadDatabase("fluff\\dinkymenus_GCN.dbl");
        LoadModel("dinkygood");
        LoadModel("dinkybad");
    }
    if ((gLevels[self->setup->level].flags & LEVEL_DINKY_GAME) && gWorld->setup->level != LEVEL_D_TMPL)
        gDinkyHudTextures = LoadDatabase("worlds\\d_phnx\\meters.dbl");
    switch (self->setup->level) {
    case LEVEL_HOLO:
    case LEVEL_HOLONED:
    case LEVEL_HOLODJR:
    case LEVEL_HOLOBRAD:
    case LEVEL_HOLOPLAY:
        break;
    case LEVEL_HOLOJIM:
        LoadDatabase("worlds\\d_phnx\\meters.dbl");
        Preload__NightmareImp();
        Preload__NightmarePuffer();
        break;
    case LEVEL_D_VINE:
        gSplitScreenBorderTextures = LoadDatabase("worlds\\d_phnx\\meters.dbl");
        Preload__ExplodingBarrel();
    case LEVEL_D_DART:
        gProgressMeterTextures = LoadDatabase("worlds\\d_phnx\\meters.dbl");
        break;
    case LEVEL_D_SKEE:
        LoadModel("chicken");
        LoadDatabase("environ\\chicken\\chicken.mdb");
        LoadDatabase("environ\\chicken\\chicken.sdb");
        LoadDatabase("environ\\chicken\\chickenProjectile.adb");
        gSplitScreenBorderTextures = LoadDatabase("worlds\\d_phnx\\meters.dbl");
        break;
    case LEVEL_D_ARENA:
        Preload__TikimenGrunt();
        Preload__NightmareStalker();
        LoadModel("tikimenshaman");
        LoadModel("tikimenwarrior");
        LoadDatabase("Environ\\tikimen\\tikimenshaman.sdb");
        LoadDatabase("Environ\\tikimen\\tikimenshaman.mdb");
        LoadDatabase("Environ\\tikimen\\tikimenwarrior.sdb");
        LoadDatabase("Environ\\tikimen\\tikimenwarrior.mdb");
        LoadModel("feather");
        LoadModel("ManaMania");
        LoadModel("nightmarespider");
        LoadDatabase("environ\\nightmare\\nightmarespider.mdb");
        LoadDatabase("environ\\nightmare\\nightmarespider.sdb");
        break;
    case LEVEL_D_FRENZY:
        LoadDatabase("worlds\\d_phnx\\meters.dbl");
        break;
    case LEVEL_DRMTWR:
        Preload__NightmareImp();
        LoadDatabase("environ\\guardian\\GrdBrkBlock.adb");
        LoadDatabase("environ\\nightmare\\impprojectile.adb");
        LoadDatabase("environ\\nightmare\\nightmareimpfall.adb");
        LoadDatabase("Environ\\guardian\\guardian.adb");
        LoadDatabase("Environ\\guardian\\guardianStage1.adb");
        LoadDatabase("Environ\\guardian\\guardianStage2.adb");
        LoadDatabase("Environ\\guardian\\guardianStage3.adb");
        LoadDatabase("Environ\\guardian\\guardian.sdb");
        LoadDatabase("Environ\\guardian\\guardian.mdb");
        LoadModel("guardian");
        LoadModel("princess");
        LoadModel("MovingDreamMana");
        LoadModel("propHelmArm");
        LoadModel("propJB");
        LoadModel("propJibolba");
        LoadModel("propbolas");
        LoadModel("propDreamstaff");
        LoadModel("TlalocSheep");
        LoadModel("Pinz");
        LoadModel("Needlz");
        LoadFile("var\\sheeptail.var");
        LoadFile("var\\nefeath.var");
        LoadFile("var\\pihair1.var");
        LoadFile("var\\pihair2.var");
        LoadFile("var\\pihair3.var");
        LoadFile("var\\pihair4.var");
        LoadFile("var\\pihair5.var");
        LoadDatabase("players\\dave\\JB.dbl");
        break;
    case LEVEL_FINAL:
        LoadModel("PropNightmareStaff");
        LoadModel("PropDreamStaff");
        LoadModel("PropDreamShaker");
        LoadModel("Guardian");
        LoadModel("PropTlalocArm");
        LoadDatabase("worlds\\d_phnx\\meters.dbl");
        LoadDatabase("players\\dave\\guardianTak.sdb");
        LoadDatabase("players\\dave\\Tak.dbl");
        LoadDatabase("players\\dave\\TakGuardian.dbl");
        LoadDatabase("players\\dave\\tlaloc.dbl");
        LoadDatabase("players\\dave\\deadjuju.dbl");
        LoadDatabase("players\\dave\\lok.dbl");
        LoadDatabase("players\\dave\\jibolba.dbl");
        LoadDatabase("Environ\\tlaloc\\tlaloc.adb");
        LoadDatabase("Environ\\tlaloc\\tlshield.adb");
        LoadDatabase("Environ\\tlaloc\\tlaloc.sdb");
        LoadDatabase("Environ\\tlaloc\\tlalocAsTak.adb");
        LoadDatabase("Environ\\tlaloc\\tlalocAsFriend.adb");
        LoadDatabase("Environ\\tlaloc\\idlebody.adb");
        LoadDatabase("Environ\\tlaloc\\idlebody.sdb");
        LoadDatabase("players\\dave\\jujuTak.sdb");
        LoadDatabase("players\\dave\\tlalocTak.sdb");
        LoadDatabase("players\\dave\\jibolbaTak.sdb");
        LoadDatabase("players\\dave\\lokTak.sdb");
        LoadDatabase("players\\dave\\dave.dbl");
        Preload__NightmareImp();
        Preload__NightmareStalker();
        Preload__NightmarePuffer();
        LoadModel("nightmarespider");
        LoadDatabase("environ\\nightmare\\nightmarespider.mdb");
        LoadDatabase("environ\\nightmare\\nightmarespider.sdb");
        break;
    case LEVEL_D_SNOW:
    case LEVEL_D_SANDAIR:
    case LEVEL_D_SNOWTRICK:
        gProgressMeterTextures = LoadDatabase("worlds\\d_phnx\\meters.dbl");
        ItemDisplay__LoadMeterSprites("fluff\\snowsprites_GCN.dbl");
        break;
    case LEVEL_PLNTRM1A:
        Preload__ExplodingBarrel();
        LoadModel("propjibolba");
        LoadModel("propJBIntercom");
    case LEVEL_PLNTRM1B:
        LoadModel("tikimenwarrior");
        LoadDatabase("Environ\\tikimen\\tikimenwarrior.sdb");
        LoadDatabase("Environ\\tikimen\\tikimenwarrior.mdb");
        break;
    case LEVEL_D_MUMMY:
    case LEVEL_D_FROGGER:
    case LEVEL_D_PULT:
        gProgressMeterTextures = LoadDatabase("worlds\\d_phnx\\meters.dbl");
        break;
    case LEVEL_D_PHNX:
        LoadModel("sunsprite");
        LoadDatabase("environ\\sunsprite\\sunsprite.adb");
        LoadModel("phoenix");
        if (!gGame->twoPlayers) {
            LoadModel("needlz");
            LoadModel("pinz");
            LoadFile("var\\nefeath.var");
            LoadFile("var\\pihair1.var");
            LoadFile("var\\pihair2.var");
            LoadFile("var\\pihair3.var");
            LoadFile("var\\pihair4.var");
            LoadFile("var\\pihair5.var");
            LoadDatabase("Environ\\needlz\\needlzDinkP.adb");
            LoadDatabase("Environ\\needlz\\needlz.mdb");
            LoadDatabase("Environ\\needlz\\needlz.sdb");
            LoadDatabase("Environ\\pinz\\pinzDinkP.adb");
            LoadDatabase("Environ\\pinz\\pinz.mdb");
            LoadDatabase("Environ\\pinz\\pinz.sdb");
        }
        LoadFile("var\\phtailmid.var");
        LoadFile("var\\phtailleft.var");
        LoadFile("var\\phtailright.var");
        LoadDatabase("Environ\\phoenix\\phoenix.adb");
        LoadDatabase("Environ\\phoenix\\phoenix.sdb");
        LoadDatabase("Environ\\phoenix\\phoenix.mdb");
        LoadDatabase("worlds\\d_phnx\\meters.dbl");
        gSplitScreenBorderTextures = LoadDatabase("worlds\\d_phnx\\meters.dbl");
        break;
    case LEVEL_D_TENNIS:
        LoadDatabase("worlds\\d_phnx\\meters.dbl");
        break;
    case LEVEL_ANMLTMPL:
        LoadModel("needlz");
        LoadModel("pinz");
        LoadFile("var\\nefeath.var");
        LoadFile("var\\pihair1.var");
        LoadFile("var\\pihair2.var");
        LoadFile("var\\pihair3.var");
        LoadFile("var\\pihair4.var");
        LoadFile("var\\pihair5.var");
        LoadDatabase("Environ\\needlz\\NeedlzAnmlTmpl1.adb");
        LoadDatabase("Environ\\needlz\\needlz.adb");
        LoadDatabase("Environ\\needlz\\needlz.mdb");
        LoadDatabase("Environ\\needlz\\needlz.sdb");
        LoadDatabase("Environ\\pinz\\PinzAnmlTmpl1.adb");
        LoadDatabase("Environ\\pinz\\pinz.adb");
        LoadDatabase("Environ\\pinz\\pinz.mdb");
        LoadDatabase("Environ\\pinz\\pinz.sdb");
        LoadModel("MiniDreamMana");
        break;
    case LEVEL_ST2RWA:
    case LEVEL_HOLOJON:
        LoadModel("propdeadjuju");
        LoadModel("proplok");
    case LEVEL_ST2RWB:
    case LEVEL_ST2RWC:
        Preload__ExplodingBarrel();
        LoadModel("big_cone");
        LoadModel("small_cone");
        LoadModel("MiniDreamMana");
        break;
    case LEVEL_DRMFORT:
        LoadModel("propnightmarestaff");
        LoadModel("propwavyrope");
        LoadModel("propjibstaff");
        LoadModel("tlalocsheep");
        LoadModel("propdeadjuju");
        LoadModel("needlz");
        LoadModel("pinz");
        LoadDatabase("Players\\Dave\\Jibolba.DBL");
        LoadDatabase("Players\\Dave\\Lok.DBL");
        LoadFile("var\\sheeptail.var");
        LoadFile("var\\nefeath.var");
        LoadFile("var\\pihair1.var");
        LoadFile("var\\pihair2.var");
        LoadFile("var\\pihair3.var");
        LoadFile("var\\pihair4.var");
        LoadFile("var\\pihair5.var");
        LoadDatabase("Environ\\needlz\\needlzbossstage1.adb");
        LoadDatabase("Environ\\needlz\\needlzbossstage2.adb");
        LoadDatabase("Environ\\needlz\\needlzbossstage3.adb");
        LoadDatabase("Environ\\needlz\\needlzbossstage4.adb");
        LoadDatabase("Environ\\needlz\\needlzdummy.adb");
        LoadDatabase("Environ\\needlz\\needlz.mdb");
        LoadDatabase("Environ\\needlz\\needlz.sdb");
        LoadDatabase("Environ\\pinz\\pinzbossstage1.adb");
        LoadDatabase("Environ\\pinz\\pinzbossstage2.adb");
        LoadDatabase("Environ\\pinz\\pinzbossstage3.adb");
        LoadDatabase("Environ\\pinz\\pinzbossstage4.adb");
        LoadDatabase("Environ\\pinz\\pinzdummy.adb");
        LoadDatabase("Environ\\pinz\\pinz.mdb");
        LoadDatabase("Environ\\pinz\\pinz.sdb");
        Preload__NightmareImp();
        Preload__NightmareStalker();
        Preload__NightmarePuffer();
        LoadModel("nightmarespawner");
        LoadDatabase("environ\\nightmare\\nightmarespawner.mdb");
        LoadDatabase("environ\\nightmare\\nightmarespawner.sdb");
        LoadModel("nightmarespider");
        LoadDatabase("environ\\nightmare\\nightmarespider.mdb");
        LoadDatabase("environ\\nightmare\\nightmarespider.sdb");
        LoadModel("NightmareSpiderAng");
        LoadDatabase("Environ\\Nightmare\\NightmareSpiderAng.sdb");
        LoadDatabase("Environ\\Nightmare\\NightmareSpiderAng.mdb");
        LoadDatabase("Environ\\Nightmare\\NightmareSpiderAng.adb");
        break;
    case LEVEL_ST1D1:
        LoadModel("explodingrockslide");
        LoadDatabase("Environ\\LevelSpecific\\explodingrockslide.mdb");
        LoadDatabase("Environ\\LevelSpecific\\explodingrockslide.adb");
        LoadModel("PropHoneyGlob");
        LoadModel("PropBarrel");
        LoadModel("PropCandy");
        LoadModel("PropPowder");
        LoadModel("PropRopeCine");
        LoadModel("PropLolliePop");
        LoadModel("PropGrapeCandy");
        LoadModel("PropLok");
        LoadModel("PropNuttySputty");
        LoadModel("PropMarshMellowSupreme");
        LoadModel("PropFish");
        LoadModel("PropCandy1");
        LoadModel("PropCandy2");
        LoadModel("PropCandy3");
        LoadModel("PropCandy4");
        LoadModel("PropSandals");
        break;
    case LEVEL_ST1D2:
        LoadModel("PropMindJuju");
        LoadModel("PropLok");
        LoadModel("PropBambooStick");
        LoadModel("PropBolaHeads");
        LoadModel("ExplodingBarrel");
        LoadModel("PropBeam");
        LoadModel("PropBoard");
        LoadModel("PropRailing");
        LoadFile("var\\MBeard.var");
        LoadFile("var\\MTail.var");
        break;
    case LEVEL_ST1D3:
        LoadModel("PropDeadJuju");
        LoadModel("PropSpear");
        break;
    case LEVEL_ARENA:
        Preload__ExplodingBarrel();
        LoadModel("PropCagedJuju");
        LoadModel("PropLok");
        LoadModel("PropElevator");
        LoadModel("PropCrate");
        LoadModel("Prop_Key");
        LoadModel("PropCavewall");
        LoadModel("PropWoodyBridgeXL");
        break;
    case LEVEL_ST1RR1:
        LoadModel("JibolbaFlea");
    case LEVEL_D_KUALIFIER:
        LoadModel("RR1_FloaterA");
        LoadModel("RR1_FloaterADark");
        LoadModel("RR1_FloaterB");
        LoadModel("RR1_FloaterBDark");
        LoadModel("RR1_FloaterC");
        LoadModel("RR1_FloaterCDark");
        break;
    case LEVEL_ST1RR2:
    case LEVEL_D_KRASHKOURSE:
        if (self->setup->level == LEVEL_D_KRASHKOURSE) {
            gProgressMeterTextures = LoadDatabase("worlds\\d_phnx\\meters.dbl");
        } else {
            LoadModel("PropLok");
            LoadModel("PropJibolba");
            LoadModel("JibolbaFlea");
            LoadModel("PropDeadJuju");
            LoadModel("PropKayak");
            LoadModel("PropSpear");
            LoadModel("PropHoofs");
        }
        LoadModel("RR2_FloaterA");
        LoadModel("RR2_FloaterADark");
        LoadModel("RR2_FloaterB");
        LoadModel("RR2_FloaterBDark");
        LoadModel("RR2_FloaterC");
        LoadModel("RR2_FloaterCDark");
        LoadModel("GolumGruntKayak");
        LoadDatabase("environ\\Woody\\RiverRunWoody.mdb");
        LoadDatabase("environ\\Woody\\RiverRunWoody.sdb");
        LoadDatabase("environ\\Woody\\RiverRunWoody.adb");
        LoadFile("var\\RiverRunWoodies.var");
        break;
    case LEVEL_ST2RR3:
        LoadModel("RR3_FloaterA");
        LoadModel("RR3_FloaterADark");
        LoadModel("RR3_FloaterB");
        LoadModel("RR3_FloaterBDark");
        LoadModel("RR3_FloaterC");
        LoadModel("RR3_FloaterCDark");
        LoadModel("big_cone");
        LoadModel("small_cone");
        break;
    case LEVEL_ST1N1:
        LoadModel("PinzDummyWood");
        LoadModel("NeedlzDummyWood");
        LoadModel("DreamStaff");
        LoadModel("Guardian");
        LoadModel("Princess");
    case LEVEL_ST1N2:
    case LEVEL_ST1N3:
        Preload__NightmareImp();
        Preload__NightmarePuffer();
        Preload__NightmareStalker();
        LoadModel("NightmareAngler");
        LoadDatabase("Environ\\Nightmare\\NightmareAngler.sdb");
        LoadDatabase("Environ\\Nightmare\\NightmareAngler.mdb");
        LoadDatabase("Environ\\Nightmare\\NightmareAngler.adb");
        break;
    case LEVEL_ST1N4:
        LoadModel("MiniDreamMana");
        break;
    case LEVEL_D_TMPL:
        LoadDatabase("Players\\Dave\\DinkyJuju.DBL");
        LoadDatabase("Players\\Dave\\dave2.dbl");
        LoadDatabase("Players\\Dave\\jb.dbl");
        LoadDatabase("Players\\Dave\\Jibolba.DBL");
        LoadDatabase("Players\\Dave\\Lok.DBL");
        LoadDatabase("Players\\Dave\\flora.DBL");
        LoadDatabase("Players\\Dave\\fauna.DBL");
        LoadDatabase("Players\\Dave\\deadjuju.DBL");
        LoadDatabase("Players\\Dave\\tlaloc.DBL");
        break;
    case LEVEL_ST2MJINT:
        LoadModel("propmoonjuju");
        LoadModel("propmoonjujuadd");
        break;
    }
    if (gLevels[self->setup->level].flags & LEVEL_TRACKS) {
        LoadDatabase("Environ\\catapult\\catapult.adb");
        LoadDatabase("Environ\\catapult\\catapult.sdb");
        LoadDatabase("Environ\\catapult\\catapult.mdb");
        LoadModel("catapult");
        LoadFile("tables\\WhlType.tbl");
        LoadFile("tables\\WhlSurf.tbd");
        LoadFile("var\\catapult.var");
        ItemDisplay__LoadMeterSprites("fluff\\catapultsprites.dbl");
    }
    if ((gLevels[self->setup->level].flags & LEVEL_DINKY_GAME) && gWorld->setup->level != LEVEL_D_TMPL)
        LoadDatabase("worlds\\d_phnx\\meters.dbl");
    SplashSpawner__LoadModels(self->splashes, self->setup->level, 0);
    if (self->setup->level >= LEVEL_ANMLTMPL && self->setup->level <= LEVEL_FINAL) {
        LoadModel("SpiritEagle");
        LoadDatabase("environ\\spiriteagle\\spiriteagle.mdb");
        LoadDatabase("environ\\spiriteagle\\spiriteagle.sdb");
        LoadDatabase("environ\\spiriteagle\\spiriteagle.adb");
    }
}

#undef LoadModel
#undef LoadFile
