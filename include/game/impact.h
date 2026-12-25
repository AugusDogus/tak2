#ifndef GAME_IMPACT_H
#define GAME_IMPACT_H
// Listeners for the impacts of rigid bodies.
#include "port/types.h"
#include "math/vec.h"
#include "game/check.h"
#include "game/ring.h"

class CActor;

// Something that is told about impacts. Name descriptive. vtable 0x8038B748
class ImpactListener {
public:
    virtual ~ImpactListener();                                  // slot 0, 0x803090E4
    virtual void ImpactListener_v01() = 0;
    virtual void ImpactListener_v02() = 0;
    // Speed along the normal and across it; 0 for an actor stands for the world.
    virtual void OnImpact(const Vec3f* pos, const Vec3f* normal, CActor* a, CActor* b, U8 surfaceA, U8 surfaceB,
        float speed, float slide) = 0;                          // slot 3
};

// Passes everything on to its listeners, which it owns. Name descriptive. vtable 0x8038B3C8
class ImpactListeners : public ImpactListener {
public:
    RingRef<ImpactListener> listeners;      // 0x04

    ImpactListeners();                                          // 0x802E7664
    virtual ~ImpactListeners();                                 // slot 0, 0x80307564
    virtual void ImpactListener_v01();                          // slot 1, 0x802E76E8
    virtual void ImpactListener_v02();                          // slot 2, 0x802E7788
    virtual void OnImpact(const Vec3f* pos, const Vec3f* normal, CActor* a, CActor* b, U8 surfaceA, U8 surfaceB,
        float speed, float slide);                              // slot 3, 0x802E7828
};
SIZE_CHECK(ImpactListeners, 0xC);

extern "C" {
extern ImpactListeners gImpactListeners;        // the only one
}

#endif
