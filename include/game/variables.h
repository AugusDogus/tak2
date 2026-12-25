#ifndef GAME_VARIABLES_H
#define GAME_VARIABLES_H
// Console variables: typed views of game values that can be read and set as text, the .var files that load them, and the
// tuning tables made of them.
#include "port/types.h"
#include "math/vec.h"
#include "game/check.h"
#include "game/chain.h"
#include "game/devices.h"
#include "game/effect.h"
#include "game/events.h"
#include "game/ring.h"

class ConsoleOutput;          // game/engine.h
class Variable;

// Variable::flags
enum {
    VAR_NO_WRITE = 0x01,      // SetFromString fails
    VAR_NO_READ = 0x02,       // GetAsString fails
    VAR_QUIET = 0x04,         // no message when the console sets it
    VAR_COMMAND = 0x08,       // set even without a value; not saved
    VAR_NOT_SAVED = 0x10
};

// Root of the variable classes (name is descriptive).
class VariableBase {
public:
    U32 flags;                // VAR_ bits
    // vtable pointer at 0x04

    virtual ~VariableBase();                            // slot 0, 0x801C6AF0
    virtual const char* GetName() = 0;                  // slot 1
    virtual const char* GetTypeName() = 0;              // slot 2
    virtual int SetFromString(const char* text) = 0;    // slot 3
    virtual char* GetAsString(char* out, int size) = 0; // slot 4, null when it cannot be read
    virtual void PostChangeEvent();                     // slot 5, 0x801C6B24, does nothing
};
SIZE_CHECK(VariableBase, 0x8);

// Variable with a name that sends an event when the console changes it.
class Variable : public VariableBase {
public:
    char name[0x30];          // 0x08
    S32 changeEvent;          // 0x38, event id, -1 for none
    GP(EventHandler) listener; // 0x3C, receiver of the event, null for all of its group

    Variable(int flags, const char* name, int changeEvent, EventHandler* listener); // 0x801C4748
    virtual ~Variable();                                // slot 0, 0x801C6B28
    virtual const char* GetName();                      // slot 1, 0x801C6B5C
    virtual void PostChangeEvent();                     // slot 5, 0x801C47AC
    virtual void* GetTarget() = 0;                      // slot 6, address of the value
};
SIZE_CHECK(Variable, 0x40);
OFFSET_CHECK(Variable, changeEvent, 0x38);

// Unit in which the text gives a float variable, for VarRealUnit__CreateWithUnit. The inverse units hold 1 / value.
enum FloatUnit {
    UNIT_REAL = 0,
    UNIT_INVERSE_REAL = 1,
    UNIT_DEGREES = 2,               // the game keeps radians
    UNIT_INVERSE_DEGREES = 3
};

typedef float (*VarConvertFn)(float value);
typedef float (*VarScaleFn)(int scaleBits, float value);    // the scale is a float, passed as its bits

// Float shown in another unit: "real", "1/real", "deg" or "1/deg".
class VarRealUnit : public Variable {
public:
    GP(F32) target;           // 0x40
    GP(char) unitName;        // 0x44
    S32 scaled;               // 0x48, the conversions take scale as their first argument
    S32 scale;                // 0x4C, a float passed on as its bits
    GP(void) toValue;         // 0x50, VarConvertFn or VarScaleFn
    GP(void) toText;          // 0x54

    VarRealUnit(int flags, const char* name, F32* target, const char* unit, void* toValue, void* toText,
                int changeEvent, EventHandler* listener);                                                // 0x801C4814
    VarRealUnit(int flags, const char* name, F32* target, const char* unit, void* toValue, void* toText, int scale,
                int changeEvent, EventHandler* listener);                                                // 0x801C4888
    virtual ~VarRealUnit();                             // slot 0, 0x801C4904
    virtual const char* GetTypeName();                  // slot 2, 0x801C6B64
    virtual int SetFromString(const char* text);        // slot 3, 0x801C49E8
    virtual char* GetAsString(char* out, int size);     // slot 4, 0x801C4A70
    virtual void* GetTarget();                          // slot 6, 0x801C6B6C
};
SIZE_CHECK(VarRealUnit, 0x58);

// Base of the integer variables.
class VarInteger : public Variable {
public:
    S32 isUnsigned;           // 0x40
    S32 hex;                  // 0x44, text is hexadecimal

    VarInteger(int flags, const char* name, int isUnsigned, int hex, int changeEvent, EventHandler* listener); // 0x801C4B18
    virtual ~VarInteger();                              // slot 0, 0x801C6B74
};
SIZE_CHECK(VarInteger, 0x48);

// "uint"
class VarInt : public VarInteger {
public:
    GP(S32) target;           // 0x48

    VarInt(int flags, const char* name, S32* target, int isUnsigned, int hex, int changeEvent, EventHandler* listener); // 0x801C4DF8
    virtual ~VarInt();                                  // slot 0, 0x801C6BA8
    virtual const char* GetTypeName();                  // slot 2, 0x801C6BDC
    virtual int SetFromString(const char* text);        // slot 3, 0x801C4E4C
    virtual char* GetAsString(char* out, int size);     // slot 4, 0x801C4E98
    virtual void* GetTarget();                          // slot 6, 0x801C6C00
};

// "uint32" or "int32"
class VarInt32 : public VarInteger {
public:
    GP(S32) target;           // 0x48

    VarInt32(int flags, const char* name, S32* target, int isUnsigned, int hex, int changeEvent, EventHandler* listener); // 0x801C4EEC
    virtual ~VarInt32();                                // slot 0, 0x801C6C08
    virtual const char* GetTypeName();                  // slot 2, 0x801C6C3C
    virtual int SetFromString(const char* text);        // slot 3, 0x801C4F40
    virtual char* GetAsString(char* out, int size);     // slot 4, 0x801C4F8C
    virtual void* GetTarget();                          // slot 6, 0x801C6C60
};

// "uint16" or "int16"; never created, so its constructor is not in the game
class VarInt16 : public VarInteger {
public:
    GP(U16) target;           // 0x48

    VarInt16(int flags, const char* name, U16* target, int isUnsigned, int hex, int changeEvent, EventHandler* listener);
    virtual ~VarInt16();                                // slot 0, 0x801C6C68
    virtual const char* GetTypeName();                  // slot 2, 0x801C6C9C
    virtual int SetFromString(const char* text);        // slot 3, 0x801C4FE0
    virtual char* GetAsString(char* out, int size);     // slot 4, 0x801C5070
    virtual void* GetTarget();                          // slot 6, 0x801C6CC0
};

// "uint8" or "int8"
class VarInt8 : public VarInteger {
public:
    GP(U8) target;            // 0x48

    VarInt8(int flags, const char* name, U8* target, int isUnsigned, int hex, int changeEvent, EventHandler* listener); // 0x801C50C4
    virtual ~VarInt8();                                 // slot 0, 0x801C6CC8
    virtual const char* GetTypeName();                  // slot 2, 0x801C6CFC
    virtual int SetFromString(const char* text);        // slot 3, 0x801C5118
    virtual char* GetAsString(char* out, int size);     // slot 4, 0x801C51A8
    virtual void* GetTarget();                          // slot 6, 0x801C6D20
};
SIZE_CHECK(VarInt, 0x4C);
SIZE_CHECK(VarInt32, 0x4C);
SIZE_CHECK(VarInt16, 0x4C);
SIZE_CHECK(VarInt8, 0x4C);

// "string"
class VarString : public Variable {
public:
    GP(char) target;          // 0x40
    S32 size;                 // 0x44

    VarString(int flags, const char* name, char* target, int size, int changeEvent, EventHandler* listener); // 0x801C51FC
    virtual ~VarString();                               // slot 0, 0x801C6D28
    virtual const char* GetTypeName();                  // slot 2, 0x801C6D5C
    virtual int SetFromString(const char* text);        // slot 3, 0x801C5250
    virtual char* GetAsString(char* out, int size);     // slot 4, 0x801C52AC
    virtual void* GetTarget();                          // slot 6, 0x801C6D68
};
SIZE_CHECK(VarString, 0x48);

// "bool"
class VarBool : public Variable {
public:
    GP(S32) target;           // 0x40

    VarBool(int flags, const char* name, S32* target, int changeEvent, EventHandler* listener); // 0x801C530C
    virtual ~VarBool();                                 // slot 0, 0x801C6D70
    virtual const char* GetTypeName();                  // slot 2, 0x801C6DA4
    virtual int SetFromString(const char* text);        // slot 3, 0x801C5358
    virtual char* GetAsString(char* out, int size);     // slot 4, 0x801C53FC
    virtual void* GetTarget();                          // slot 6, 0x801C6DB0
};
SIZE_CHECK(VarBool, 0x44);

// "toggle": a bool that changes when it is set without a value
class VarToggle : public VarBool {
public:
    VarToggle(const char* name, S32* target, int changeEvent, EventHandler* listener); // 0x801C5468
    virtual ~VarToggle();                               // slot 0, 0x801C6DB8
    virtual const char* GetTypeName();                  // slot 2, 0x801C6DEC
    virtual int SetFromString(const char* text);        // slot 3, 0x801C54C0
};
SIZE_CHECK(VarToggle, 0x44);

// "real", "deg" or another scale of a float that also keeps the reciprocal; never created
class VarReal : public Variable {
public:
    GP(F32) target;           // 0x40
    GP(F32) reciprocal;       // 0x44
    F32 scale;                // 0x48, value of one unit of the text

    VarReal(int flags, const char* name, F32* target, F32* reciprocal, float scale, int changeEvent, EventHandler* listener);
    virtual ~VarReal();                                 // slot 0, 0x801C6DF8
    virtual const char* GetTypeName();                  // slot 2, 0x801C558C
    virtual int SetFromString(const char* text);        // slot 3, 0x801C5618
    virtual char* GetAsString(char* out, int size);     // slot 4, 0x801C56B4
    virtual void* GetTarget();                          // slot 6, 0x801C6E2C
};
SIZE_CHECK(VarReal, 0x4C);

// "vector" or "unit vector"
class VarVector : public Variable {
public:
    GP(Vec3f) target;         // 0x40
    S32 normalize;            // 0x44

    VarVector(int flags, const char* name, Vec3f* target, int normalize, int changeEvent, EventHandler* listener); // 0x801C5738
    virtual ~VarVector();                               // slot 0, 0x801C6E34
    virtual const char* GetTypeName();                  // slot 2, 0x801C6E68
    virtual int SetFromString(const char* text);        // slot 3, 0x801C578C
    virtual char* GetAsString(char* out, int size);     // slot 4, 0x801C58E4
    virtual void* GetTarget();                          // slot 6, 0x801C6E8C
};
SIZE_CHECK(VarVector, 0x48);

// "4x4 matrix"; never created
class VarMatrix4 : public Variable {
public:
    GP(F32) target;           // 0x40

    VarMatrix4(int flags, const char* name, F32* target, int changeEvent, EventHandler* listener);
    virtual ~VarMatrix4();                              // slot 0, 0x801C6E94
    virtual const char* GetTypeName();                  // slot 2, 0x801C6EC8
    virtual int SetFromString(const char* text);        // slot 3, 0x801C597C
    virtual char* GetAsString(char* out, int size);     // slot 4, 0x801C5B74
    virtual void* GetTarget();                          // slot 6, 0x801C6ED4
};

// "3x3 matrix"; never created
class VarMatrix3 : public Variable {
public:
    GP(F32) target;           // 0x40

    VarMatrix3(int flags, const char* name, F32* target, int changeEvent, EventHandler* listener);
    virtual ~VarMatrix3();                              // slot 0, 0x801C6EDC
    virtual const char* GetTypeName();                  // slot 2, 0x801C6F10
    virtual int SetFromString(const char* text);        // slot 3, 0x801C5C2C
    virtual char* GetAsString(char* out, int size);     // slot 4, 0x801C5D7C
    virtual void* GetTarget();                          // slot 6, 0x801C6F1C
};

// Named set of variables; a .var file fills one (name from the recovered methods).
struct VariableContext {
    char name[0x20];
    S32 checkTargets;         // 0x20, set for the global context: each address is listed only once in targets
    GP(char) scriptPath;      // 0x24, its .var file
    RingRef<Variable> variables; // 0x28
    GP(Array<GP(void)>) targets; // 0x30, addresses of all values

    VariableContext(const char* name, int checkTargets);               // 0x801C5DFC
    VariableContext(const char* name, int checkTargets, int capacity); // 0x801C5EF8
    ~VariableContext();                                                // 0x801C6074
};
SIZE_CHECK(VariableContext, 0x34);
OFFSET_CHECK(VariableContext, variables, 0x28);

// Command of the console. The handler is a method of CConsole stored as a pointer to member: exec, global, context, end,
// verbosity, help, contexts, list, save and echo.
struct ConsoleCommand {
    S16 thisDelta;
    S16 vtableIndex;
    GP(void) handler;         // 0x04, int (CConsole*, const char* command, const char* arguments)
    GP(const char) name;      // 0x08
    GP(const char) help;      // 0x0C
};
SIZE_CHECK(ConsoleCommand, 0x10);

// Command and variable console; also reads all .var files.
class CConsole {
public:
    GP(ConsoleOutput) output;
    S32 verbosity;            // 0x04, highest level that is printed: 0 only plain output, 1 errors, 2 notices, 3 debug
    RingRef<VariableContext> contexts; // 0x08, the first is "global"
    GP(VariableContext) current; // 0x10
    GP(char) line;            // 0x14, buffer for the command that is run
    S32 lineSize;             // 0x18
    GP(ConsoleCommand) commands; // 0x1C
    S32 commandCount;         // 0x20
    GP(char) directory;       // 0x24, prefix of the .var file names

    CConsole();                                         // 0x801C1794
    ~CConsole();                                        // 0x801C18FC
};
SIZE_CHECK(CConsole, 0x28);
OFFSET_CHECK(CConsole, commands, 0x1C);

// Set of tuning values that a section of a .var file loads (name from the recovered methods).
class TuningTable : public EventHandler {
public:
    GP(char) name;            // 0x1C
    GP(TuningTable) next;     // 0x20

    TuningTable();                                      // 0x801CDA94
    virtual ~TuningTable();                             // slot 0, 0x801CDADC
    virtual void Register();                            // slot 2, 0x801D5918: binds each value to its name and default
    virtual int GetDataSize() = 0;                      // slot 3, bytes of values after this base; also tells the kinds apart
};
SIZE_CHECK(TuningTable, 0x24);

// All loaded tuning tables.
struct TuningTableList {
    GP(TuningTable) first;
};

// Tuning tables of the game. The class names are descriptive, the fields have the names used in the files.

// Sections PinzTVillageAI and NeedlzTVillageAI have the same values.
struct TVillageParameters {
    F32 RotateSpeed;
    F32 GetAmmoRunSpeed;
    F32 AmmoPickupDistSquared;
    S32 AmmoRefuel;
    F32 AttackRunSpeed;       // 0x10
    F32 AttackTimeout;
    F32 AttackThrowDist;
    F32 AttackThrowVel;
    F32 WeGotHitTimeout;      // 0x20
    F32 HeadSizeSpringK;
    F32 HeadSizeDampen;
    S32 HitsUntilDeath;
};
class PinzTVillageVars : public TuningTable {
public:
    TVillageParameters values; // 0x24

    virtual ~PinzTVillageVars();                                    // slot 0, 0x8002EBC4
    virtual void HandleEvent(int id, void* data, CActor* sender);   // slot 1, 0x8002F008
    virtual void Register();                                        // slot 2, 0x8002EBE4
    virtual int GetDataSize();                                      // slot 3, 0x8002F00C
};
class NeedlzTVillageVars : public TuningTable {
public:
    TVillageParameters values; // 0x24

    virtual ~NeedlzTVillageVars();                                  // slot 0, 0x8002EDE0
    virtual void HandleEvent(int id, void* data, CActor* sender);   // slot 1, 0x8002EFFC
    virtual void Register();                                        // slot 2, 0x8002EE00
    virtual int GetDataSize();                                      // slot 3, 0x8002F000
};
SIZE_CHECK(PinzTVillageVars, 0x54);
SIZE_CHECK(NeedlzTVillageVars, 0x54);

// Section RiverRunWoodies.
class RiverRunWoodyVars : public TuningTable {
public:
    RiverRunWoodyTuning values;   // 0x24

    virtual ~RiverRunWoodyVars();                                   // slot 0, 0x801849CC
    virtual void HandleEvent(int id, void* data, CActor* sender);   // slot 1, 0x80184DF0
    virtual void Register();                                        // slot 2, 0x801849EC
    virtual int GetDataSize();                                      // slot 3, 0x80184DF4
};
SIZE_CHECK(RiverRunWoodyVars, 0x68);

// Aim of a trampoline.
class TrampolineTargetVars : public TuningTable {
public:
    TrampolineTarget values;      // 0x24

    virtual ~TrampolineTargetVars();                                // slot 0, 0x801846D4
    virtual void HandleEvent(int id, void* data, CActor* sender);   // slot 1, 0x80184DFC
    virtual void Register();                                        // slot 2, 0x801848C4
    virtual int GetDataSize();                                      // slot 3, 0x80184E00
};
SIZE_CHECK(TrampolineTargetVars, 0x40);

// Spring of a trampoline.
class TrampolineVars : public TuningTable {
public:
    TrampolineTuning values;      // 0x24

    virtual ~TrampolineVars();                                      // slot 0, 0x801846B4
    virtual void HandleEvent(int id, void* data, CActor* sender);   // slot 1, 0x801846F4, updates the computed values
    virtual void Register();                                        // slot 2, 0x80184728
    virtual int GetDataSize();                                      // slot 3, 0x80184E08
};
SIZE_CHECK(TrampolineVars, 0x50);

class NapalmBlobVars : public TuningTable {
public:
    NapalmBlobSettings values;    // 0x24

    NapalmBlobSettings* Settings() { return &values; }

    virtual ~NapalmBlobVars();                                      // slot 0, 0x801843A4
    virtual void HandleEvent(int id, void* data, CActor* sender);   // slot 1, 0x80184E10
    virtual void Register();                                        // slot 2, 0x801843C4
    virtual int GetDataSize();                                      // slot 3, 0x80184E14
};
SIZE_CHECK(NapalmBlobVars, 0x40);

// Values of a dangling chain. While ChainVars::chain is set, Register binds the fields of that chain instead of these.
class DynamicBoneChainParams : public TuningTable {
public:
    ChainVars values;         // 0x24

    ChainVars* Settings() { return &values; }

    virtual ~DynamicBoneChainParams();                              // slot 0, 0x8025A31C
    virtual void HandleEvent(int id, void* data, CActor* sender);   // slot 1, 0x8025A948
    virtual void Register();                                        // slot 2, 0x8025A364
    virtual int GetDataSize();                                      // slot 3, 0x8025A94C
};
SIZE_CHECK(DynamicBoneChainParams, 0x7C);

// In the file the names of the values are "Sprite%d_" and the field name.
class SpriteEffectVars : public TuningTable {
public:
    SpriteEffectSettings values;// 0x24

    SpriteEffectSettings* Settings() { return &values; }

    virtual ~SpriteEffectVars();                                    // slot 0, 0x80308B70
    virtual void HandleEvent(int id, void* data, CActor* sender);   // slot 1, 0x8030909C
    virtual void Register();                                        // slot 2, 0x80308B90
    virtual int GetDataSize();                                      // slot 3, 0x803090A0
};
SIZE_CHECK(SpriteEffectVars, 0x114);

extern "C" {
extern GP(CConsole) gConsole;
extern GP(TuningTableList) gTuning;
extern S32 gVariableChanged;              // set when the console changes a variable
extern GP(char) gWorldVarFiles;         // packed .var files of the world; while set, variables are not created
}

#endif
