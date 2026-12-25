#include "port/types.h"
struct Vehicle;
typedef void (Vehicle::*Handler)();
struct Slot { S32 link; GP(char) vt; GP(Vehicle) owner; Handler fn; S32 f14; void Set(Vehicle* o, Handler f) { owner = o; fn = f; } };
struct Player { char p0[0x22c]; char tbl[0x1a0]; GP(Slot) f3cc; GP(Slot) f3d0; GP(Slot) f3d4; char p3d8[0x2c]; GP(Slot) f404; };
struct Vehicle {
    GP(Player) pl; GP(char) vt; char phys[0xb0]; char walk[0x25c]; char ride[0x1e4];
    Slot a, b, c, d;
    char p558[0x24]; S32 f57c; char p580[0x70]; F32 f5f0;
    void OnHook() asm("fn_8014F8A8");
};
extern "C" int fn_80150BE0(char*, char*);
extern "C" void fn_8014AB68(char*);
extern "C" void fn_80123B04(char*);
extern "C" void fn_8014C280(Vehicle* p)
{
    p->f57c = 0;
    p->a.Set(p, &Vehicle::OnHook); p->pl->f3cc = &p->a;
    p->b.Set(p, &Vehicle::OnHook); p->pl->f3d0 = &p->b;
    p->c.Set(p, &Vehicle::OnHook); p->pl->f3d4 = &p->c;
    p->d.Set(p, &Vehicle::OnHook); p->pl->f404 = &p->d;
    fn_80150BE0(p->phys, p->pl->tbl);
    p->f5f0 = 3.0f;
    fn_8014AB68(p->walk);
    fn_80123B04(p->ride);
}
