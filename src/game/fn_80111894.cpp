#include "port/types.h"
struct Mtx44 {
    F32 m[16];
    void SetIdentity() {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f;
        m[4] = 0.0f; m[5] = 1.0f; m[6] = 0.0f; m[7] = 0.0f;
        m[8] = 0.0f; m[9] = 0.0f; m[10] = 1.0f; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    }
};
struct Node { char pad[0x40]; Mtx44 local; };
extern "C" {
char* fn_80066874(void);
void fn_800FC350(void*);
void Task__KillMatching(int, int);
int fn_8023D070(void*);
void fn_8028741C(void*, int);
void Bone__MarkTransformDirty(Node*);
int Skeleton__FindBoneByName(void* tbl, GP(Node)* out, const char* name);
}
struct State {
    char pad[4];
    virtual void V0(); virtual void V1();
    virtual int Wants(int a, float t);   // 2
    virtual void Enter(int a, float t);  // 3
    virtual void V4(); virtual void V5(); virtual void V6();
    virtual int Begin();                 // 7
    virtual void End();                  // 8
    virtual int Again();                 // 9
};
struct Model { char pad[0xc]; GP(void) nodes; };
struct Object {
    char pad[0x30];
    virtual void A0(); virtual void A1(); virtual void A2(); virtual void A3(); virtual void A4(); virtual void A5();
    virtual void A6(); virtual void A7(); virtual void A8(); virtual void A9(); virtual void A10(); virtual void A11();
    virtual void A12(); virtual void A13(); virtual void A14(); virtual void A15(); virtual void A16();
    virtual void V17();
    virtual void A18(); virtual void A19();
    virtual void V20();
};
struct Player : Object {
    char p34[0x80 - 0x34];
    GP(Model) model;
    char p84[0x32c - 0x84];
    S32 state;
    char p330[0x3bc - 0x330];
    GP(S32) flags[0x13];
    S32 result;
    GP(State) states[12];
    char p43c[0x60fc - 0x43c];
    S32 slot;
    char p6100[0x6188 - 0x6100];
    GP(void) fxA; GP(void) fxB;
    void SetState(int i, int a, float t) {
        if (i != state) {
            if (state <= 0xb) states[state]->End();
            state = i;
            states[i]->Enter(a, t);
            result = states[state]->Begin();
        } else {
            states[i]->Enter(a, t);
            result = states[i]->Again();
        }
    }
};
// Reset a player for a (re)spawn: the 19 optional flags are cleared, the named node's matrix is set to identity,
// the screen fade is reset, the two effects stopped; then the first of the 12 states that accepts (a, t) becomes
// current, two refresh virtuals run, the player's HUD slot is reset and fn_8023D070 finishes.
extern "C" void fn_80111894(Player* pl, int a, float t)
{
    int i;
    for (i = 0; i < 0x13; i++) {
        if (pl->flags[i]) *pl->flags[i] = 0;
    }
    GP(Node) node;
    if (Skeleton__FindBoneByName(pl->model->nodes, &node, "Tak")) {
        node->local.SetIdentity();
        Bone__MarkTransformDirty(node);
    }
    Task__KillMatching(0x1b000000, (int)0xff000000);
    if (pl->fxA) fn_8028741C(pl->fxA, 0);
    if (pl->fxB) fn_8028741C(pl->fxB, 0);
    for (i = 0; i <= 0xb; i++) {
        if (pl->states[i]->Wants(a, t)) {
            pl->SetState(i, a, t);
            break;
        }
    }
    pl->V17();
    pl->V20();
    fn_800FC350(fn_80066874() + (pl->slot * 0x260 + 0x2d18));
    fn_8023D070(pl);
}
