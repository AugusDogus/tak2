// CDevice: the shrines, totems and other fixed devices that the player uses.
#include "game/functions.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/files.h"
#include "game/scene.h"
#include "game/script.h"
#include "game/world.h"

// Values of an entry "warp" of the persistent data.
enum {
    kWarpKnown = 0,
    kWarpUsed = 4               // the player used the shrine
};
enum { kWarpMatch = MATCH_NAME | MATCH_KEY | MATCH_LEVEL };

enum { kDeviceHovers = 4 };     // DeviceType::flags

extern "C" {
extern S32 gRandomSeed;                // random seed

}

DeviceName kDeviceNames[] = {
    { "shrine", DEVICE_SHRINE },
    { "health_shrine", DEVICE_HEALTH_SHRINE },
    { "warp_shrine", DEVICE_WARP_SHRINE },
    { "animal_totem", DEVICE_ANIMAL_TOTEM },
    { "alchemy_shrine", DEVICE_ALCHEMY_SHRINE },
    { "choose_animal", DEVICE_CHOOSE_ANIMAL },
    { "telescope", DEVICE_TELESCOPE },
    { "", DEVICE_NONE }
};

DeviceType kDeviceTypes[] = {
    { DEVICE_SHRINE, kDeviceHovers },
    { DEVICE_HEALTH_SHRINE, 0 },
    { DEVICE_WARP_SHRINE, 0 },
    { DEVICE_ANIMAL_TOTEM, 0 },
    { DEVICE_ALCHEMY_SHRINE, 0 },
    { DEVICE_CHOOSE_ANIMAL, 0 },
    { DEVICE_TELESCOPE, 0 },
    { DEVICE_NONE, 0 }
};

CDevice::CDevice() : CFloater(*kClass_Device)
{
    deviceType = 0;
    emitter = 0;
}

CDevice::~CDevice() {}

// Reads the settings of the section device_info. The kind of the device follows from its name.
int CDevice::Setup()
{
    int i = 0;
    kind = DEVICE_NONE;
    deviceType = 0;
    used = 0;
    if (!CFloater::Setup()) return 0;
    PropertyStream__OnRead(&gAttrReader);
    AttribReader_BeginSection(&gAttrReader, "device_info");
    const char* deviceName = name;
    if (deviceName) {
        int n = 0;
        while (strlen(kDeviceNames[n].name) && strcasecmp(deviceName, kDeviceNames[n].name)) n++;
        if (strlen(kDeviceNames[n].name)) kind = kDeviceNames[n].kind;
    }
    for (; kDeviceTypes[i].kind; i++)
        if (kDeviceTypes[i].kind == kind) {
            deviceType = &kDeviceTypes[i];
            break;
        }
    if (!deviceType) deviceType = &kDeviceTypes[i];
    id = 0;
    unsigned number = Attr__ReadInt(&gAttrReader, "device_ID", "ID");
    if (number <= 31) id = 1 << number;
    extraInfo = 0;
    strcpy(linkedInstance, "");
    switch (kind) {
    case DEVICE_ANIMAL_TOTEM: {
        S32 totemIds[4] = { 9, 10, 11, 12 };
        id = totemIds[number];
        extraInfo = Attr__ReadInt(&gAttrReader, "device_extraInfo", "extraInfo");
        enemiesLeft = 0;
        int level = gWorld->setup->level;
        int waits = 0;
        if (level == LEVEL_ST2RAA || level == LEVEL_ST2RAB) waits = 1;
        needsSaveValue = waits;
        if (waits) {
            strcpy(saveValueName, CWorld__GetLevelDir(gWorld));
            strcat(saveValueName, "TotemsActivated");
        }
        category |= kLayer00000004;
        CSimple__SetBoxSize(this, 0.0f, 0.0f, 0.0f);
        break;
    }
    case DEVICE_TELESCOPE: {
        char* linked = Attr__ReadString(&gAttrReader, "device_linked_instance", "linked_instance");
        if (linked) {
            strncpy(linkedInstance, linked, sizeof(linkedInstance));
            linkedInstance[sizeof(linkedInstance) - 1] = 0;
        }
        break;
    }
    }
    if (deviceType->flags & kDeviceHovers) {
        hoverTime = 0.0f;
        home = CActor::pos;
        spinTimeLeft = 0.0f;
        spinSpeed = 0.0f;
    }
    return 1;
}

// A warp shrine that is not hidden gets an entry in the persistent data.
void CDevice::PostSetup()
{
    switch (kind) {
    case DEVICE_WARP_SHRINE: {
        bool hidden = ts_GetVarInt(ts, TS_THREAD_AI, "bHidden");
        if (!hidden) {
            if (!PersistentData__FindFirst(&gGame->persistentData, "warp", ts->info->name, gWorld->setup->level, 0, kWarpMatch))
                PersistentData__SetValue(&gGame->persistentData, "warp", ts->info->name, gWorld->setup->level, kWarpKnown);
        }
        break;
    }
    case DEVICE_SHRINE:
        category |= kLayer00000004.Plus(kLayer02000000);
        break;
    }
}

extern "C" {
// The player uses the device.
void CDevice__Use(CDevice* self, CAvatar*)
{
    switch (self->kind) {
    case DEVICE_ANIMAL_TOTEM:
        CDevice__StartTotemEffect(self);
        self->used = 1;
        break;
    case DEVICE_SHRINE:
        self->used = 1;
        break;
    case DEVICE_WARP_SHRINE:
        PersistentData__SetValue(&gGame->persistentData, "warp", self->ts->info->name, gWorld->setup->level, kWarpUsed);
        PauseMenu__OpenWarpDialog(gWorld->hud, self);
        break;
    case DEVICE_CHOOSE_ANIMAL:
        CPersistentData__SetInt(&gGame->persistentData, "takanimal", self->id);
        CProtagonist__DisableCollision(self);
        break;
    case DEVICE_HEALTH_SHRINE:
    case DEVICE_TELESCOPE:
        break;
    }
}

// Whether the device is active: a shrine after its use, a totem when its enemies are gone and its saved value is set (it
// is used at once then), any other device always.
int CDevice__IsActive(CDevice* self)
{
    int active = 1;
    int kind = self->kind;
    switch (kind) {
    case DEVICE_ANIMAL_TOTEM:
        active = 0;
        if (self->enemiesLeft == 0 &&
            (self->needsSaveValue == 0 || CPersistentData__GetInt(&gGame->persistentData, self->saveValueName)))
            active = 1;
        if (active && !self->used) CDevice__Use(self, 0);
        break;
    case DEVICE_SHRINE:
        active = self->used;
        break;
    }
    return active;
}
}

// A hovering device moves up and down and turns to the left or right for 1 to 3 seconds at a time. A totem counts its
// enemies and gets less transparent the fewer are left.
void CDevice::PreUpdate()
{
    CSimple::PreUpdate();
    if (deviceType->flags & kDeviceHovers) {
        float dt = gTime.dt;
        float time = hoverTime + dt;
        hoverTime = time;
        spinTimeLeft = spinTimeLeft - dt;
        if (ts->info->drawnFrame == gSceneMgr.frame) {
            float slow = sinf(time + time);
            float three = 3.0f;         // for the time, the longest turn and the speed
            float fast = sinf(hoverTime * three);
            CFloater__SetHeight(this, (slow + fast) * 0.15f + home.y);
            if (!(spinTimeLeft > 0.0f)) {
                spinTimeLeft = RandRange(&gRandomSeed, 1.0f, three);
                if (Rand__RangeInt(&gRandomSeed, 0, 10) <= 4) spinSpeed = three;
                else spinSpeed = -3.0f;
            }
            CSimple__SetRotVelY(this, spinSpeed);
        }
    }
    if (kind == DEVICE_ANIMAL_TOTEM && extraInfo) {
        int left = EnemyGroup__CountLeft(extraInfo);
        enemiesLeft = left;
        ts->alpha = 1.0f / ((float)left + 1.0f);
    }
}

extern "C" {
// Starts the particles that show the animal of a totem.
void CDevice__StartTotemEffect(CDevice* self)
{
    if (self->emitter == 0) {
        int animal;
        switch (self->id) {
        case 9: animal = 0; break;
        case 10: animal = 1; break;
        case 11: animal = 2; break;
        case 12: animal = 3; break;
        }
        const char* effects[4] = { "TotemIndicatorBear", "TotemIndicatorSquirrel", "TotemIndicatorFrog", "TotemIndicatorBoar" };
        self->emitter = (U32)ParticleEmitter__Create(effects[animal], &self->CActor::pos, 0, 0, 0, 0, 1, 0, -1);
    }
}
}

const char* CDevice::GetTypeName() { return "Device"; }

extern "C" {
// Size of the part of the save record that belongs to CDevice.
int CDevice__GetOwnSaveSize(CDevice*) { return 16; }
}

int CDevice::GetSaveSize() { return CDevice__GetOwnSaveSize(this) + CFloater::GetSaveSize(); }

int CDevice::SaveRestore(void* record, int save)
{
    if (save) *(S32*)record = used;
    else used = *(S32*)record;
    CFloater::SaveRestore((char*)record + CDevice__GetOwnSaveSize(this), save);
    return CDevice::GetSaveSize();
}
