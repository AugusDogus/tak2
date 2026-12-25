// Construction and destruction of the global objects of the world effects: the listeners for impacts, the particles for
// collisions, the display shake, two noise generators and the ripples of the screen effect.
#include "game/functions.h"
#include "game/impact.h"
#include "game/offset.h"
#include "game/ring.h"
#include "game/screen_ripples.h"
#include "game/surface_pairs.h"
#include "game/water.h"
#include "game/inline/placement_new.h"

typedef RingRef<ScreenRipple> ScreenRipples;

extern "C" {
extern char ImpactListener__vtable[];             // vtable of ImpactListener

extern Vec2f kLightGlowTexCoords[4];           // texture coordinates of the corners, for the light glows
extern Vec2f kLensFlareTexCoords[4];           // the same for the lens flares
extern char gLensFlareNoise[];             // noise generator of the lens flares
extern char gPerlinNoise[];             // noise generator of the wave signals
extern Vec3f kEffectGravity;              // gravity
extern Vec3f kEffectDown;              // down
extern void* gUnusedRecord;              // never read

// Destructor of ImpactListeners. The vtable is that of the base, whose destructor follows.
void ImpactListeners__dtor(ImpactListeners* self, int flags)
{
    self->listeners.~RingRef<ImpactListener>();
    OFF(void*, self, 0) = ImpactListener__vtable;
    if (flags & 1) delete (void*)self;
}

// Constructs the globals (construct = 1) or destroys them, for the only priority that is used.
void WorldEffects__ConstructOrDestroyStatics(int construct, int priority)
{
    if (priority != 0xFFFF) return;
    if (construct) {
        new (&gImpactListeners) ImpactListeners;
        CollPartRecord__Construct(&gCollPartRecord);
        Vec2f* uv = kLightGlowTexCoords;
        uv->Set(0.0f, 0.0f);
        uv++;
        uv->Set(1.0f, 0.0f);
        uv++;
        uv->Set(1.0f, 1.0f);
        uv++;
        uv->Set(0.0f, 1.0f);
        Vec2f* uv2 = kLensFlareTexCoords;
        uv2->Set(0.0f, 0.0f);
        uv2++;
        uv2->Set(1.0f, 0.0f);
        uv2++;
        uv2->Set(1.0f, 1.0f);
        uv2++;
        uv2->Set(0.0f, 1.0f);
        MotionBlur__Construct(&gDisplayShake);
        PerlinNoise__Construct((PerlinNoise*)gLensFlareNoise);
        PerlinNoise__Construct((PerlinNoise*)gPerlinNoise);
        kEffectGravity.Set(0.0f, -9.8f, 0.0f);
        kEffectDown.Set(0.0f, -1.0f, 0.0f);
        gUnusedRecord = UnusedRecord__ctor((UnusedRecord*)operator new(0x24));
        // The loops that the compiler makes for an array of objects; two for loops give other code.
        ScreenRipples (*row)[2] = gScreenRipples;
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
        if (gScreenRipples != 0) {
            ScreenRipples* ripples = &gScreenRipples[0][0] + 4;
            while (ripples != &gScreenRipples[0][0]) (--ripples)->~ScreenRipples();
        }
        MotionBlur__Destroy(&gDisplayShake, 2);
        CollPartRecord__Destroy(&gCollPartRecord, 2);
        ImpactListeners__dtor(&gImpactListeners, 2);
    }
}
}
