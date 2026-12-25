#include "port/types.h"
struct Model { char pad[0xf0]; GP(void) channels[4]; char p100[0x74]; GP(char) skin; };
struct Prop { S32 id; GP(Model) model; GP(char) skel; };
extern "C" int fn_8023AEF8(char*, Model*);
extern "C" void BoneChainSet__Destroy(char*, int);
extern "C" int fn_8023D6B0(char*, Model*);
extern "C" void fn_802A57D4(Model*, int);
extern "C" void fn_802B0D28(char*);
extern "C" int RenderInstance__FreeInstanceData(Model*);
extern "C" int MemFree(Model*);
struct Props {
    GP(char) owner; GP(char) buf; Prop props[17]; S32 held;
};
// Destructor of a player's props.
extern "C" void fn_80119F44(Props* p, int f)
{
    if (p->held && p->props[0].model) {
        fn_8023AEF8(p->owner, p->props[0].model);
        PORT_F(GP(char), p->owner, 0xa0) = p->props[0].skel;
    }
    if (p->buf) delete[] p->buf;
    for (int i = 1; i <= 16; i++) {
        if (p->props[i].skel) BoneChainSet__Destroy(p->props[i].skel, 3);
        if (p->props[i].model) {
            fn_8023D6B0(p->owner, p->props[i].model);
            for (int k = 0; k <= 3; k++) {
                if (p->props[i].model->channels[k]) fn_802A57D4(p->props[i].model, k);
            }
            fn_802B0D28(p->props[i].model->skin);
            RenderInstance__FreeInstanceData(p->props[i].model);
            MemFree(p->props[i].model);
        }
    }
    if (f & 1) operator delete(p);
}
