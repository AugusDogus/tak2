// Construction and destruction of the global objects of the world effects: the listeners for impacts, the particles for
// collisions, the display shake, two noise generators and the ripples of the screen effect.
#include "game/functions.h"
#include "game/impact.h"
#include "game/offset.h"
#include "game/ring.h"
#include "game/screen_ripples.h"
#include "game/water.h"

inline void* operator new(unsigned, void* p) { return p; }

typedef RingRef<ScreenRipple> ScreenRipples;

extern "C" {
extern char lbl_8038B748[];             // vtable of ImpactListener

extern char lbl_803E0300[];             // the particles for collisions, a record of gSurfaceMaterials
extern Vec2f lbl_803E0330[4];           // texture coordinates of the corners, for the light glows
extern Vec2f lbl_803E0350[4];           // the same for the lens flares
extern char lbl_803E0370[];             // display shake
extern char lbl_803E03C4[];             // noise generator of the lens flares
extern char lbl_803E3BFC[];             // noise generator of the wave signals
extern Vec3f lbl_803E7434;              // gravity
extern Vec3f lbl_803E7440;              // down
extern void* lbl_804060D8;              // never read

// Destructor of ImpactListeners. The vtable is that of the base, whose destructor follows.
void ImpactListenerList__dtor(ImpactListeners* self, int flags)
{
    self->listeners.~RingRef<ImpactListener>();
    OFF(char*, self, 0) = lbl_8038B748;
    if (flags & 1) delete (void*)self;
}

// Constructs the globals (construct = 1) or destroys them, for the only priority that is used.
void fn_80307698(int construct, int priority)
{
    if (priority != 0xFFFF) return;
    if (construct) {
        new (&lbl_803E02F4) ImpactListeners;
        CollPartRecord__Construct(lbl_803E0300);
        Vec2f* uv = lbl_803E0330;
        uv->Set(0.0f, 0.0f);
        uv++;
        uv->Set(1.0f, 0.0f);
        uv++;
        uv->Set(1.0f, 1.0f);
        uv++;
        uv->Set(0.0f, 1.0f);
        Vec2f* uv2 = lbl_803E0350;
        uv2->Set(0.0f, 0.0f);
        uv2++;
        uv2->Set(1.0f, 0.0f);
        uv2++;
        uv2->Set(1.0f, 1.0f);
        uv2++;
        uv2->Set(0.0f, 1.0f);
        DisplayShake__Construct(lbl_803E0370);
        PerlinNoise__Construct(lbl_803E03C4);
        PerlinNoise__Construct(lbl_803E3BFC);
        lbl_803E7434.Set(0.0f, -9.8f, 0.0f);
        lbl_803E7440.Set(0.0f, -1.0f, 0.0f);
        lbl_804060D8 = fn_802F55C8((char*)operator new(0x24));
        // The loops that the compiler makes for an array of objects; two for loops give other code.
        ScreenRipples (*row)[2] = lbl_803E748C;
        int rowsLeft = 1;
        do {
            int left = rowsLeft - 1;
            int columnsLeft = 1;
            ScreenRipples (*next)[2] = row + 1;
            ScreenRipples* ripples = *row;
            do {
                new (ripples) ScreenRipples(8, 8, 1);
                ripples++;
            } while (--columnsLeft != -1);
            rowsLeft = left;
            row = next;
        } while (rowsLeft != -1);
    } else {
        if (lbl_803E748C != 0) {
            ScreenRipples* ripples = &lbl_803E748C[0][0] + 4;
            while (ripples != &lbl_803E748C[0][0]) (--ripples)->~ScreenRipples();
        }
        DisplayShake__Destroy(lbl_803E0370, 2);
        CollPartRecord__Destroy(lbl_803E0300, 2);
        ImpactListenerList__dtor(&lbl_803E02F4, 2);
    }
}
}
