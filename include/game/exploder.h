#ifndef GAME_EXPLODER_H
#define GAME_EXPLODER_H
// Things that break and the pieces they leave.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "math/mtx.h"
#include "game/floater.h"
#include "game/rigid_body.h"

struct Emitter;
struct Instance;
struct ModelRef;

// A flying piece of something broken. The type name is original, the C by analogy.
class CShatterPieces : public CRigidBody {
public:
    S32 surfaceType;                // 0x348
    F32 lifeTime;                   // 0x34C
    F32 fadeTime;                   // 0x350
    F32 timeLeft;                   // 0x354, of the life, then of the fade
    F32 age;                        // 0x358
    S32 holdLife;                   // 0x35C, while set the life does not run; nothing sets it
    S32 fading;                     // 0x360
    S32 collides;                   // 0x364
    S32 applyLighting;              // 0x368, takes the colour of the ground below
    U32 emitter;                    // 0x36C, id of an Emitter
    Vec3f scale;                    // 0x370

    CShatterPieces();
    CShatterPieces(ModelRef* model, const Vec3f& position, const Mtx33& rotation, const Vec3f& velocity, const Vec3f& spin,
                   float lifeTime, int collides, int applyLighting, float fadeTime);    // 0x800A08A0
    virtual const char* GetTypeName();                                  // slot 4, 0x800A1D0C
    virtual ~CShatterPieces();                                          // slot 6, 0x800A0A1C
    virtual int CreateInstance(ModelRef* model);                             // slot 7, 0x800A0AA0
    virtual void Step(F32 dt);                                     // slot 15, 0x800A17F0
    virtual void PostUpdate();                                           // slot 16, 0x800A1BFC
    virtual void AdjustInstanceMatrix();                                           // slot 21, 0x800A102C
    virtual void BeginStep();                               // slot 25, 0x800A1A84
    virtual CActor* GetActor();                               // RigidBodyInterface slot 5, 0x801832A8
    virtual int GetSurfaceType(const Vec3f& point, const Vec3f& dir, int part); // RigidBodyInterface slot 11, 0x801832A0
};
SIZE_CHECK(CShatterPieces, 0x37C);
OFFSET_CHECK(CShatterPieces, timeLeft, 0x354);
OFFSET_CHECK(CShatterPieces, emitter, 0x36C);
#ifdef UNIT_COPIES       // see game/unit.h
inline int CShatterPieces::GetSurfaceType(const Vec3f& point, const Vec3f& dir, int part) { return surfaceType; }
inline CActor* CShatterPieces::GetActor() { return this; }
#endif

// A piece that a breakable object turns into.
struct BreakPiece {
    GP(Instance) model;             // hidden, stands where the piece starts
    GP(CShatterPieces) debris;      // 0x04, 0 until the object breaks
    Vec3f offset;                   // 0x08
    GP(BreakPiece) next;            // 0x14
};
SIZE_CHECK(BreakPiece, 0x18);

// CExploder::subType, from the setting sub_type.
enum ExploderSubType {
    EXPLODER_LOG_JAM_A = 1,         // "RR1 - Log Jam A"
    EXPLODER_LOG_JAM_B = 2,
    EXPLODER_RR2_BREAKABLE_A = 3,
    EXPLODER_RR2_BREAKABLE_B = 4,
    EXPLODER_RR3_BREAKABLE_A = 5,
    EXPLODER_RR3_BREAKABLE_B = 6,
    EXPLODER_NATURAL_BRIDGE = 7,    // "AnmlTmpl - Natural Bridge"
    EXPLODER_RIFT_KILL = 8          // "RiftKill - Breakable"
};

// A breakable object. Name from the debug print of the class sizes; members named after the settings of exploder_info.
class CExploder : public CMover {
public:
    char basePiece[50];             // 0x5CC, the pieces are the instances of this name with a number behind it
    char baseEmitter[50];           // 0x5FE
    char pieceEmitter[50];          // 0x630
    char soundName[50];             // 0x662
    char respawnSoundName[50];      // 0x694
    char respawnPartfx[50];         // 0x6C6
    S32 subType;                    // 0x6F8, ExploderSubType
    S32 pinata;                     // 0x6FC
    S32 alchemyBush;                // 0x700
    S32 splashDamage;               // 0x704, breaking it sends a blast
    S32 rhinoBreaks;                // 0x708
    S32 catapultBreaks;             // 0x70C
    S32 catapultStoneBreaks;        // 0x710
    S32 boarBreaks;                 // 0x714
    S32 emuBreaks;                  // 0x718
    S32 throneBreaks;               // 0x71C
    S32 riftBreaks;                 // 0x720
    S32 meleeBreaks;                // 0x724
    S32 projectileBreaks;           // 0x728
    S32 acornBreaks;                // 0x72C
    S32 exploderBreaks;             // 0x730
    S32 takGrenadeBreaks;           // 0x734
    S32 avatarBreaks;               // 0x738
    S32 landingBreaks;              // 0x73C
    S32 specialAttacks;             // 0x740
    S32 useAsPieceEffect;           // 0x744, one effect for each piece
    S32 hitsToBreak;                // 0x748
    S32 hitCount;                   // 0x74C
    S32 specialAttackType;          // 0x750, -1: none
    S32 spawn;                      // 0x754
    S32 spawnType;                  // 0x758
    S32 breakPending;               // 0x75C
    S32 piecesCollide;              // 0x760
    S32 piecesApplyLighting;        // 0x764
    S32 spawnFloaters;              // 0x768
    S32 riverFloatersCollide;       // 0x76C, given to the floaters
    S32 riverFloaters[5];           // 0x770, model of each floater, 0: none
    F32 riverFloaterLifespan;       // 0x784
    F32 splashRadius;               // 0x788
    F32 splashDamageAmount;         // 0x78C
    F32 breakDelay;                 // 0x790, counts down while breakPending
    F32 pieceLifeTime;              // 0x794
    S32 respawn;                    // 0x798
    S32 respawnPending;             // 0x79C
    F32 respawnTime;                // 0x7A0
    F32 respawnLeft;                // 0x7A4
    GP(CActor) spawnedActor;        // 0x7A8, set by a script; it does not respawn while there is one
    GP(BreakPiece) pieces;          // 0x7AC
    S32 intact;                     // 0x7B0
    S32 hitsLeft;                   // 0x7B4

    CExploder();                                                        // 0x800898EC
    virtual const char* GetTypeName();                                  // slot 4, 0x800929EC
    virtual ~CExploder();                                               // slot 6, 0x800899F8
    virtual void PreUpdate();                                           // slot 14, 0x8008CA94
    virtual int GetSaveSize();                                            // slot 22, 0x80092A00
    virtual int SaveRestore(void* record, int save);                      // slot 23, 0x80092A3C
    virtual void BeginStep();                               // slot 25, 0x8008CB30
    virtual int TryGrab(CActor* other, Contact* contact);       // slot 32, 0x8008BC84
    virtual void OnTouched(CActor* other, Contact* contact);      // slot 33, 0x8008BC8C
    virtual int HitByWeapon(CActor* by, Weapon* weapon, Vec3f* point, Vec3f* normal, F32 a, F32 b,
                    char* xf, S32* result, int surface);                // slot 35, 0x8008C35C
    virtual int Setup();                                           // slot 45, 0x80089A88
    virtual int GetCollisionUse();                                           // slot 55, 0x8008CB64
    virtual int ReadLogJamSettings();                                   // slot 65, 0x8008AB54
    virtual int ReadRiver2Settings();                                   // slot 66, 0x8008B068
    virtual int ReadRiver3Settings();                                   // slot 67, 0x8008B57C
    virtual void HandleEvent(int id, void* data, CActor* sender);       // EventHandler slot 1, 0x8008CBC0
};
SIZE_CHECK(CExploder, 0x7B8);
OFFSET_CHECK(CExploder, respawnPartfx, 0x6C6);
OFFSET_CHECK(CExploder, subType, 0x6F8);
OFFSET_CHECK(CExploder, meleeBreaks, 0x724);
OFFSET_CHECK(CExploder, spawn, 0x754);
OFFSET_CHECK(CExploder, splashRadius, 0x788);
OFFSET_CHECK(CExploder, pieces, 0x7AC);

// Sound of a breaking object, by the name of its pieces.
struct BreakSound {
    char basePiece[50];
    char sound[50];
    F32 volume;
};
SIZE_CHECK(BreakSound, 0x68);

enum { kNumBreakSounds = 7 };

extern "C" BreakSound gBreakSounds[kNumBreakSounds];

#endif
