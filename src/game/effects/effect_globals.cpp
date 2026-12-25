// Construction and destruction of the global objects of the world effects: the listeners for impacts, the particles for
// collisions, the display shake, two noise generators and the ripples of the screen effect.
#define OWNS_8030531C
#include "game/functions.h"
#include "game/offset.h"
#include "game/ring.h"
#include "game/water.h"

inline void* operator new(unsigned, void* p) { return p; }

// Gets told of the impacts of rigid bodies.
struct ImpactListener {
    virtual ~ImpactListener();          // 0x803090E4
};

// Listener that passes everything on to others.
struct ImpactListenerList {
    void* vtable;
    RingRef<ImpactListener> listeners;
};
SIZE_CHECK(ImpactListenerList, 0xC);

// Ripple of the full screen effect, made by ScreenRipples__Add. Its wave is of the class that the water surfaces use.
struct ScreenRipple {
    F32 attack, hold, decay;            // seconds
    char unk_0C[8];
    F32 time;                           // 0x14, in the current phase
    F32 level;                          // 0x18, 0..1
    F32 x, y, radius, invEdge;          // 0x1C
    S32 outside;                        // 0x2C
    WaterSignal* wave;                  // 0x30
    S32 scatter;                        // 0x34
    S32 endless;                        // 0x38

    ~ScreenRipple() { delete wave; }
};
SIZE_CHECK(ScreenRipple, 0x3C);
typedef RingRef<ScreenRipple> ScreenRipples;

extern "C" {
extern char lbl_8038B748[];             // vtable of ImpactListener

extern ImpactListenerList lbl_803E02F4;
extern char lbl_803E0300[];             // the particles for collisions, a record of gSurfaceMaterials
extern Vec2f lbl_803E0330[4];           // texture coordinates of a whole texture
extern Vec2f lbl_803E0350[4];           // the same once more
extern char lbl_803E0370[];             // display shake
extern char lbl_803E03C4[];             // noise generators
extern char lbl_803E3BFC[];
extern Vec3f lbl_803E7434;              // gravity
extern Vec3f lbl_803E7440;              // down
extern void* lbl_804060D8;              // never read
extern ScreenRipples lbl_803E748C[2][2];    // by layer and axis

// Destructor of ImpactListenerList
void ImpactListenerList__dtor(ImpactListenerList* self, int flags)
{
    self->listeners.~RingRef<ImpactListener>();
    self->vtable = lbl_8038B748;
    if (flags & 1) delete (void*)self;
}

// Constructs the globals (construct = 1) or destroys them, for the only priority that is used.
void fn_80307698(int construct, int priority)
{
    if (priority != 0xFFFF) return;
    if (construct) {
        CollPart__CreateStatics((char*)&lbl_803E02F4);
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
