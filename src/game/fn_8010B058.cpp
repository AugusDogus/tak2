#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_8036A930[], lbl_8036A910[], lbl_8036A8E8[], lbl_8036A9D8[];   // player vtables
extern char lbl_8036AB78[], lbl_8036E640[], lbl_80373600[];                   // base class vtables
extern GP(char) lbl_80404EDC;            // HUD
extern GP(void) lbl_803C5550;
void fn_80111158(char*, int);
void fn_8004FA08(void);
void fn_801BB9E0(void*);                 // operator delete
void fn_801BC5D8(int, int);
void fn_801C0E70(char*);                 // stop sound handle
void fn_802A4D94(void*);
void fn_8011A85C(char*, char*);          // powers: set owner
void fn_8010C2A0(char*);
void fn_80052074(int);
void fn_80052810(void);
void fn_802D6D6C(void*, int);
void fn_801C9E40(void*, int);
void fn_80119F44(void*, int);
void fn_80182AD8(void*, int);
void fn_8014C24C(void*, int);
void fn_8013027C(void*, int);
void fn_80152EB8(void*, int);
void fn_80142708(void*, int);
void fn_80177934(void*);
void fn_8016B630(void*, int);
void fn_8011C9EC(void*, int);
void fn_801CA458(char*, int);
void fn_8025013C(char*, int);            // base destructor
void* memmove(void*, const void*, unsigned);
void* memset(void*, int, unsigned);
}
struct Sub4 { char pad[4]; VS6(a) virtual void Shutdown(); };   // +0x38
// Player destructor (see the constructor fn_8010AC24): leaves its state, releases sounds, effects and owned
// allocations, empties the pointer array at +0x5be0 (popping from the front while the running index is below the
// shrinking count, so only every other element is freed, as in the original), destroys the member objects in reverse
// order and ends in the base destructor with the caller's flags.
extern "C" void fn_8010B058(char* pl, S32 flags)
{
    F(GP(char), pl, 0x190) = lbl_8036A930;
    F(GP(char), pl, 0x1ac) = lbl_8036A910;
    F(GP(char), pl, 0x1c8) = lbl_8036A8E8;
    F(GP(char), pl, 0x30) = lbl_8036A9D8;
    fn_80111158(pl, 0);
    fn_8004FA08();
    F(S32, pl, 0x6364) = 0;
    F(GP(Sub4), pl, 0x408)->Shutdown();
    if (F(GP(char), pl, 0x330) != 0 && F(S32, F(GP(char), pl, 0x330), 0x10) != 0)
        fn_801BB9E0(F(GP(void), pl, 0x330));
    fn_801BC5D8(0x1b000000, (int)0xff000000);
    if (F(S32, pl, 0x6108) != 0) {
        fn_801C0E70(pl + 0x6108);
        F(S32, pl, 0x6108) = 0;
    }
    if (F(GP(void), pl, 0x6748) != 0) {
        fn_802A4D94(F(GP(void), pl, 0x6748));
        F(GP(void), pl, 0x6748) = 0;
    }
    if (F(GP(void), pl, 0x6360) != 0)
        fn_801BB9E0(F(GP(void), pl, 0x6360));
    fn_8011A85C(F(GP(char), pl, 0x5bf8), 0);
    fn_8010C2A0(pl);
    fn_80052074(F(S32, pl, 0x60fc));
    if (F(S32, lbl_80404EDC, 0x54b8) != 0)
        fn_80052810();
    {
        char* model = F(GP(char), pl, 0x80);
        if (F(GP(void), model, 0xc) == lbl_803C5550)
            F(GP(void), model, 0xc) = 0;
    }
    fn_801C0E70(pl + 0x652c);
    fn_801C0E70(pl + 0x6530);
    fn_801C0E70(pl + 0x6368);
    char* arr = pl + 0x5be0;
    for (S32 i = 0; i < F(S32, arr, 4); i++) {
        void* first = F(GP(GP(void)), pl, 0x5be0)[0];
        S32 n = F(S32, arr, 4);
        if (0 < n) {
            char* data = F(GP(char), arr, 0);
            if (n - 1 > 0)
                memmove(data, data + 4, (n - 1) * 4);
            S32 left = F(S32, arr, 4) - 1;
            F(S32, arr, 4) = left;
            if (F(S32, arr, 0x10) != 0)
                memset(F(GP(char), arr, 0) + left * 4, 0, 4);
        }
        fn_801BB9E0(first);
    }
    fn_802D6D6C(pl + 0x6548, 2);
    fn_801C9E40(pl + 0x6394, 2);
    if (F(GP(void), pl, 0x6378) != 0)
        fn_801BB9E0(F(GP(void), pl, 0x6378));
    fn_80119F44(pl + 0x5fe0, 2);
    fn_80182AD8(pl + 0x5bfc, 2);
    if (F(GP(void), pl, 0x5be0) != 0)
        fn_801BB9E0(F(GP(void), pl, 0x5be0));
    fn_8014C24C(pl + 0x4ad0, 2);
    fn_8013027C(pl + 0x1938, 2);
    fn_80152EB8(pl + 0x17c4, 2);
    fn_80142708(pl + 0x156c, 2);
    F(GP(char), pl, 0x440) = lbl_8036AB78;
    fn_80177934(pl + 0x43c);
    fn_8016B630(pl + 0x444, 2);
    fn_8011C9EC(pl + 0x22c, 2);
    F(GP(char), pl, 0x1c8) = lbl_8036E640;
    fn_801CA458(pl + 0x194, 0);
    F(GP(char), pl, 0x190) = lbl_80373600;
    fn_8025013C(pl, flags);
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+0x408=0x92600000,a1+0x330=0,0x92610010=0,a1+0x6108=0,a1+0x6748=0,a1+0x6360=0x92630000,a1+0x5bf8=0x92640000,a1+0x60fc=0,0x80404EDC=0x92800000,0x928054b8=0,a1+0x80=0x92650000,0x803C5550=0x92660000,0x9265000c=0x92670000,a1+0x5be0=0x92700000,a1+0x5be4=0,a1+0x5bf0=0,a1+0x6378=0x92680000,0x92700000=0x92710000,0x92700004=0x92710100,0x92700008=0x92710200,0x9270000c=0x92710300,0x92700010=0x92710400,0x92700014=0x92710500
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=1 PPC_POKE=a1+0x408=0x92600000,a1+0x330=0x92610000,0x92610010=1,a1+0x6108=1,a1+0x6748=0x92620000,a1+0x6360=0,a1+0x5bf8=0x92640000,a1+0x60fc=1,0x80404EDC=0x92800000,0x928054b8=1,a1+0x80=0x92650000,0x803C5550=0x92660000,0x9265000c=0x92660000,a1+0x5be0=0x92700000,a1+0x5be4=1,a1+0x5bf0=1,a1+0x6378=0,0x92700000=0x92710000,0x92700004=0x92710100,0x92700008=0x92710200,0x9270000c=0x92710300,0x92700010=0x92710400,0x92700014=0x92710500
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=2 PPC_POKE=a1+0x408=0x92600000,a1+0x330=0x92610000,0x92610010=0,a1+0x6108=0,a1+0x6748=0x92620000,a1+0x6360=0x92630000,a1+0x5bf8=0x92640000,a1+0x60fc=0,0x80404EDC=0x92800000,0x928054b8=0,a1+0x80=0x92650000,0x803C5550=0x92660000,0x9265000c=0x92670000,a1+0x5be0=0x92700000,a1+0x5be4=2,a1+0x5bf0=0,a1+0x6378=0x92680000,0x92700000=0x92710000,0x92700004=0x92710100,0x92700008=0x92710200,0x9270000c=0x92710300,0x92700010=0x92710400,0x92700014=0x92710500
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=3 PPC_POKE=a1+0x408=0x92600000,a1+0x330=0x92610000,0x92610010=1,a1+0x6108=1,a1+0x6748=0,a1+0x6360=0,a1+0x5bf8=0x92640000,a1+0x60fc=1,0x80404EDC=0x92800000,0x928054b8=1,a1+0x80=0x92650000,0x803C5550=0x92660000,0x9265000c=0x92660000,a1+0x5be0=0x92700000,a1+0x5be4=3,a1+0x5bf0=1,a1+0x6378=0,0x92700000=0x92710000,0x92700004=0x92710100,0x92700008=0x92710200,0x9270000c=0x92710300,0x92700010=0x92710400,0x92700014=0x92710500
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+0x408=0x92600000,a1+0x330=0x92610000,0x92610010=0,a1+0x6108=0,a1+0x6748=0x92620000,a1+0x6360=0x92630000,a1+0x5bf8=0x92640000,a1+0x60fc=0,0x80404EDC=0x92800000,0x928054b8=0,a1+0x80=0x92650000,0x803C5550=0x92660000,0x9265000c=0x92670000,a1+0x5be0=0x92700000,a1+0x5be4=4,a1+0x5bf0=0,a1+0x6378=0x92680000,0x92700000=0x92710000,0x92700004=0x92710100,0x92700008=0x92710200,0x9270000c=0x92710300,0x92700010=0x92710400,0x92700014=0x92710500
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=1 PPC_POKE=a1+0x408=0x92600000,a1+0x330=0x92610000,0x92610010=1,a1+0x6108=1,a1+0x6748=0x92620000,a1+0x6360=0,a1+0x5bf8=0x92640000,a1+0x60fc=1,0x80404EDC=0x92800000,0x928054b8=1,a1+0x80=0x92650000,0x803C5550=0x92660000,0x9265000c=0x92660000,a1+0x5be0=0x92700000,a1+0x5be4=5,a1+0x5bf0=1,a1+0x6378=0,0x92700000=0x92710000,0x92700004=0x92710100,0x92700008=0x92710200,0x9270000c=0x92710300,0x92700010=0x92710400,0x92700014=0x92710500
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=2 PPC_POKE=a1+0x408=0x92600000,a1+0x330=0x92610000,0x92610010=0,a1+0x6108=0,a1+0x6748=0,a1+0x6360=0x92630000,a1+0x5bf8=0x92640000,a1+0x60fc=0,0x80404EDC=0x92800000,0x928054b8=0,a1+0x80=0x92650000,0x803C5550=0x92660000,0x9265000c=0x92670000,a1+0x5be0=0x92700000,a1+0x5be4=1,a1+0x5bf0=0,a1+0x6378=0x92680000,0x92700000=0x92710000,0x92700004=0x92710100,0x92700008=0x92710200,0x9270000c=0x92710300,0x92700010=0x92710400,0x92700014=0x92710500
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=3 PPC_POKE=a1+0x408=0x92600000,a1+0x330=0x92610000,0x92610010=1,a1+0x6108=1,a1+0x6748=0x92620000,a1+0x6360=0,a1+0x5bf8=0x92640000,a1+0x60fc=1,0x80404EDC=0x92800000,0x928054b8=1,a1+0x80=0x92650000,0x803C5550=0x92660000,0x9265000c=0x92660000,a1+0x5be0=0x92700000,a1+0x5be4=3,a1+0x5bf0=1,a1+0x6378=0,0x92700000=0x92710000,0x92700004=0x92710100,0x92700008=0x92710200,0x9270000c=0x92710300,0x92700010=0x92710400,0x92700014=0x92710500
