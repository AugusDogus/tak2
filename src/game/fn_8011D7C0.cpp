// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_RET=fn_801BB8D8=0x92500000,fn_801BB95C=0x92600000
#include "port/types.h"
#include "game/alloc.h"
extern "C" {
extern char lbl_8036AE88[];              // vtable of the animation event handlers
int fn_80086240(char*, int);             // inventory constructor
void fn_80115048(void*, void*, const char*, int);   // register a named member handler on the player
}
struct Vec3f {
    F32 x, y, z;
    void Set(F32 a, F32 b, F32 c) { x = a; y = b; z = c; }
    void Zero() { z = y = x = 0.0f; }
};
struct Array {
    GP(S32) data;
    S32 count, cap, grow, clearOnFree, f14;
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
    Array(int n)
    {
        data = PORT_NEW_ARR(S32, n);
        count = 0; cap = n; grow = n;
        clearOnFree = 0;
        f14 = 0;
    }
};
struct ArrayRef {
    GP(Array) r;
    S32 owns;
    void Init(int n, int own = 0)
    {
        r = new Array(n);
        owns = own;
    }
};
struct Holder;
typedef void (Holder::*Handler)();
struct EventFunctor {
    GP(char) vt;
    GP(Holder) owner;
    Handler fn;
    void Clear() { vt = lbl_8036AE88; owner = 0; fn = 0; }
    EventFunctor* Set(Holder* o, Handler f) { owner = o; fn = f; return this; }
};
// A player's item holder: animation event handlers, an inventory and a list of pending items.
struct Holder {
    EventFunctor onNew, onHide, onShow, onLaunch, onCollide;
    char inv[0x354];
    S32 f3a4;
    Vec3f f3a8;
    F32 scale;
    S32 f3b8;
    S32 f3bc;
    char p3c0[0x18];
    ArrayRef list;
    GP(char) pl;
    void A() asm("fn_8011E534");
    void B() asm("fn_8011E5DC");
    void C() asm("fn_8011E600");
    void D() asm("fn_8011E624");
    void E() asm("fn_8011E664");
};
// Constructor: empty handlers, inventory and list, then the handlers are registered on the owner by name.
extern "C" Holder* fn_8011D7C0(Holder* o, char* owner)
{
    o->onNew.Clear();
    o->onHide.Clear();
    o->onShow.Clear();
    o->onLaunch.Clear();
    o->onCollide.Clear();
    fn_80086240(o->inv, 0);
    o->list.Init(8);
    o->f3a4 = 1;
    o->f3bc = 1;
    o->pl = owner;
    o->f3a8.Zero();
    o->scale = 1.0f;
    o->onNew.owner = o;
    o->onNew.fn = &Holder::A;
    fn_80115048(o->pl, &o->onNew, "NewWeapon", 0);
    fn_80115048(o->pl, o->onHide.Set(o, &Holder::B), "WeaponHide", 0);
    fn_80115048(o->pl, o->onShow.Set(o, &Holder::C), "WeaponShow", 0);
    fn_80115048(o->pl, o->onLaunch.Set(o, &Holder::D), "WeaponLaunch", 0);
    fn_80115048(o->pl, o->onCollide.Set(o, &Holder::E), "WeaponEnableCollision", 0);
    return o;
}
