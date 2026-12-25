#ifndef GAME_NAPALM_H
#define GAME_NAPALM_H
// Burning drops of napalm.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "math/mtx.h"
#include "game/events.h"
#include "game/model.h"
#include "game/pool.h"

class Sfx3DPlayer;   // of game/sound.h

// Settings of the napalm blobs, the values of a NapalmBlobVars (game/variables.h). The names are the original ones.
struct NapalmBlobSettings {
    F32 fStickiness;
    F32 fElasticity;
    F32 fTimeConstant;
    F32 fGravity;                   // 0x0C
    F32 fAlpha;
    F32 fLifetime;                  // 0x14
    F32 fShrinkTime;                // 0x18
};
SIZE_CHECK(NapalmBlobSettings, 0x1C);

// NapalmBlob::kind
enum {
    kNapalmFuel = 0,                // an explosion lights it
    kNapalmPuddle = 1               // counts for NapalmManager__IsInPuddle
};

// NapalmBlob::flags
enum {
    kNapalmStuck = 0x1,
    kNapalmHasInstance = 0x4,       // the instance is in the scene
    kNapalmTouched = 0x8            // met another blob in this frame
};

class NapalmManager;

// A drop of napalm that sticks where it lands, joins others and burns. Name after "napalmblob" and NapalmBlobVars.
struct NapalmBlob {
    GP(NapalmBlob) prev;
    GP(NapalmBlob) next;
    GP(NapalmBlobSettings) settings; // 0x08
    Vec3f pos;                      // 0x0C
    Vec3f vel;                      // 0x18
    char unk_24[0xC];
    Vec3f normal;                   // 0x30, of the surface it is on
    char unk_3C[0x18];
    Mtx44 rot;                      // 0x54
    char unk_94[4];
    Vec3f scale;                    // 0x98
    F32 size;                       // 0xA4
    F32 sizeSpeed;                  // 0xA8
    F32 fuse;                       // 0xAC, explodes at 0 when it was more
    F32 lifetime;                   // 0xB0, then it shrinks
    F32 flyTime;                    // 0xB4, disappears at 0 when it was not
    F32 pulse;                      // 0xB8, amplitude
    F32 pulseAngle;                 // 0xBC
    F32 pulseBase;                  // 0xC0
    U32 emitter;                    // 0xC4, handle of the smoke
    U8 kind;                        // 0xC8
    char unk_C9[3];
    S32 canBurn;                    // 0xCC, otherwise it gives off steam when it is lit
    U32 flags;                      // 0xD0
    Instance instance;              // 0xD4
    InstanceInfo info;              // 0x184
    GP(NapalmManager) mgr;          // 0x1C4

    ~NapalmBlob();                                                      // 0x80081634
    void Grow(float s)
    {
        float n = s * 0.1f + size;
        if (!(n <= 0.2f)) n = 0.2f;
        size = n;
    }
};
SIZE_CHECK(NapalmBlob, 0x1C8);
OFFSET_CHECK(NapalmBlob, normal, 0x30);
OFFSET_CHECK(NapalmBlob, rot, 0x54);
OFFSET_CHECK(NapalmBlob, size, 0xA4);
OFFSET_CHECK(NapalmBlob, kind, 0xC8);
OFFSET_CHECK(NapalmBlob, instance, 0xD4);
OFFSET_CHECK(NapalmBlob, mgr, 0x1C4);

// All napalm blobs, vtable 0x80368778. Name descriptive.
class NapalmManager : public EventHandler {
public:
    PoolList<NapalmBlob> blobs;     // 0x1C
    GP(Sfx3DPlayer) sfx;            // 0x3C, sound group "Napalm"
    S32 ready;                      // 0x40, the model is loaded

    NapalmManager();                                                    // 0x80082AB4
    virtual ~NapalmManager();                                           // slot 0, 0x80082D90
    virtual void HandleEvent(int id, void* data, CActor* sender);       // slot 1, 0x80083BE0
};
SIZE_CHECK(NapalmManager, 0x44);
OFFSET_CHECK(NapalmManager, blobs, 0x1C);
OFFSET_CHECK(NapalmManager, sfx, 0x3C);

#endif
