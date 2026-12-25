#ifndef GAME_DEVICE_H
#define GAME_DEVICE_H
// Shrines, totems and other fixed devices.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "game/floater.h"

// CDevice::kind, named after the table of device names.
enum DeviceKind {
    DEVICE_NONE = 0,
    DEVICE_SHRINE = 1,
    DEVICE_HEALTH_SHRINE = 2,
    DEVICE_WARP_SHRINE = 3,
    DEVICE_ANIMAL_TOTEM = 4,
    DEVICE_ALCHEMY_SHRINE = 5,
    DEVICE_CHOOSE_ANIMAL = 6,
    DEVICE_TELESCOPE = 7
};

struct DeviceName {
    GP(char) name;
    S32 kind;                       // DeviceKind
};
SIZE_CHECK(DeviceName, 0x8);

struct DeviceType {
    S32 kind;                       // DeviceKind
    U32 flags;                      // 4: hovers and turns
};
SIZE_CHECK(DeviceType, 0x8);

// Shrines, totems and other fixed devices. The type name is original, the C by analogy; settings: device_info.
class CDevice : public CFloater {
public:
    S32 kind;                       // 0x4EC, DeviceKind
    S32 id;                         // 0x4F0, a bit from the setting device_ID; for a totem a number from 9 to 12
    GP(const DeviceType) deviceType;// 0x4F4
    S32 extraInfo;                  // 0x4F8, setting; a totem stays locked while enemies of this group live
    char linkedInstance[32];        // 0x4FC, setting of a telescope
    Vec3f home;                     // 0x51C, a hovering device
    F32 hoverTime;                  // 0x528
    F32 spinTimeLeft;               // 0x52C
    F32 spinSpeed;                  // 0x530
    S32 used;                       // 0x534
    S32 unk_538;
    S32 enemiesLeft;                // 0x53C
    S32 needsSaveValue;             // 0x540, a totem of some levels waits for saveValueName
    char saveValueName[32];         // 0x544, "<level directory>TotemsActivated"
    U32 emitter;                    // 0x564, id of an Emitter
    char unk_568[0x30];

    CDevice();                                                          // 0x80086B0C
    virtual const char* GetTypeName();                                  // slot 4, 0x8008737C
    virtual ~CDevice();                                                 // slot 6, 0x80086B80
    virtual void PreUpdate();                                           // slot 14, 0x8008711C
    virtual int GetSaveSize();                                            // slot 22, 0x80087390
    virtual int SaveRestore(void* record, int save);                      // slot 23, 0x800873CC
    virtual int Setup();                                           // slot 45, 0x80086BD4
    virtual void PostSetup();                                          // slot 46, 0x80086EB4
};
SIZE_CHECK(CDevice, 0x598);
OFFSET_CHECK(CDevice, home, 0x51C);
OFFSET_CHECK(CDevice, saveValueName, 0x544);
OFFSET_CHECK(CDevice, emitter, 0x564);

extern "C" {
extern DeviceName kDeviceNames[];               // the last row has an empty name
extern DeviceType kDeviceTypes[];
}

#endif
